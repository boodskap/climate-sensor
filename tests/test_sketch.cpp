// Runs the sketch itself against a pretend sensor chip on the I2C wires. Runs on a computer:
// tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "room_climate.ino"

static int failures_ = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures_++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;

// ---------- The pretend chip ----------

struct FakeChip {
  bool fitted = true, four = false, damaged = false;
  uint8_t address = 0x44;
  float celsius = 26, percent = 60;

  bool powered = false, heated = false;
  uint32_t poweredAt = 0, poweredFor = 0;
  bool hostClock = true, hostData = true;  // true: let go
  bool pullData = false;                   // the chip pulls the data wire down
  enum { kIdle, kAddress, kWrite, kRead } state = kIdle;
  int bits = 0, sent = 0;
  uint8_t shift = 0, command[2] = {}, commandSize = 0, reply[6] = {};
  bool acknowledging = false, ready = false;
  uint32_t readyAt = 0;

  bool data() const { return powered && hostData && !pullData; }

  void fill() {
    const uint16_t t = static_cast<uint16_t>((celsius + 45) / 175 * 65535);
    const uint16_t h = static_cast<uint16_t>((four ? (percent + 6) / 125 : percent / 100) * 65535);
    const uint8_t raw[6] = {uint8_t(t >> 8), uint8_t(t), 0, uint8_t(h >> 8), uint8_t(h), 0};
    memcpy(reply, raw, 6);
    reply[2] = climate::crc8(reply, 2) ^ (damaged ? 1 : 0);
    reply[5] = climate::crc8(reply + 3, 2);
  }
  void power(bool on) {
    if (on && !powered) {
      poweredAt = fakeMs;
      state = kIdle;
      pullData = acknowledging = ready = false;
    }
    if (!on && powered) poweredFor += fakeMs - poweredAt;
    powered = on;
  }
  void wires(bool clock, bool dataWire) {
    const bool oldClock = hostClock, oldData = hostData;
    hostClock = clock;
    hostData = dataWire;
    if (!fitted || !powered || fakeMs - poweredAt < 2) return;
    if (oldClock && clock && oldData && !dataWire) {  // start
      state = kAddress;
      bits = 0;
      acknowledging = pullData = false;
      return;
    }
    if (oldClock && clock && !oldData && dataWire) {  // stop
      if (state == kWrite && commandSize) {
        const bool known = four ? commandSize == 1 && command[0] == 0xFD : commandSize == 2 && command[0] == 0x24 && command[1] == 0;
        ready = known;
        heated |= four && command[0] == 0x24;
        readyAt = fakeMs + (four ? 9 : 16);
      }
      state = kIdle;
      return;
    }
    if (!oldClock && clock) rise();
    if (oldClock && !clock) fall();
  }

 private:
  void rise() {
    if (state == kIdle || acknowledging) {
      if (state == kRead && acknowledging && hostData) state = kIdle;  // the host has had enough
      return;
    }
    if (state != kRead) shift = shift << 1 | hostData;
    bits++;
  }
  void fall() {
    if (state == kIdle) {
      pullData = false;
      return;
    }
    if (acknowledging) {
      acknowledging = pullData = false;
      bits = 0;
      if (state == kAddress) {
        state = shift & 1 ? kRead : kWrite;
        commandSize = 0;
        sent = 0;
      } else if (state == kRead) {
        sent++;
      }
      if (state == kRead) offer();
      return;
    }
    if (bits < 8) {
      if (state == kRead) offer();
      return;
    }
    acknowledging = true;
    pullData = false;
    if (state == kAddress) {
      const bool mine = shift >> 1 == address && (!(shift & 1) || (ready && fakeMs >= readyAt));
      if (!mine) {
        state = kIdle;
        acknowledging = false;
        return;
      }
      if (shift & 1) fill();
      pullData = true;
    } else if (state == kWrite) {
      if (commandSize < 2) command[commandSize++] = shift;
      pullData = true;
    }
  }
  void offer() { pullData = sent < 6 && !(reply[sent] >> (7 - bits) & 1); }
};
static FakeChip chip;

static uint8_t mode[8] = {}, level[8] = {};
static void apply() {
  chip.power(mode[D0] == OUTPUT && level[D0] == HIGH);
  // Unpowered, the pull-ups are at 0 V. Nobody may push a wire up, or it would feed the chip.
  CHECK(!(mode[D6] == OUTPUT && level[D6] == HIGH) && !(mode[D7] == OUTPUT && level[D7] == HIGH));
  chip.wires(mode[D6] != OUTPUT && mode[D6] != INPUT_PULLDOWN, mode[D7] != OUTPUT && mode[D7] != INPUT_PULLDOWN);
}
void pinMode(uint8_t pin, uint8_t m) { mode[pin] = m; apply(); }
void digitalWrite(uint8_t pin, uint8_t l) { level[pin] = l; apply(); }
int digitalRead(uint8_t pin) { return pin == D7 && chip.data() ? HIGH : LOW; }

// ---------- The sensor's life ----------

static int earlyReports = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      earlyReports++;
      round();
    }
    delay(2000);
  }
}
static int32_t value(const sensorlink::Report& r, uint8_t code) { return r.values.get(code, -9999); }

int main() {
  setup();
  // Every kind of board, at both addresses
  for (int kind = 0; kind < 4; kind++) {
    chip.four = kind & 1;
    chip.address = kind & 2 ? 0x45 : 0x44;
    chip.celsius = 26.3f;
    chip.percent = 61.2f;
    sensor = ShtSensor(PIN_POWER, PIN_CLOCK, PIN_DATA);  // as after a restart
    const sensorlink::Report r = round();
    CHECK(r.values.list[0].code == sensorlink::kTemperature && r.values.list[0].value == 263);
    CHECK(r.values.list[1].code == sensorlink::kHumidity && r.values.list[1].value == 612);
    CHECK(value(r, sensorlink::kMouldRisk) == 0 && value(r, sensorlink::kSensorFault) == 0);
    CHECK(sensor.chip() == (chip.four ? climate::Chip::kSht4x : climate::Chip::kSht3x));
    CHECK(!chip.powered);
  }
  CHECK(!chip.heated);
  sensor = ShtSensor(PIN_POWER, PIN_CLOCK, PIN_DATA);
  chip.four = false;
  chip.address = 0x44;
  chip.celsius = -4.5f;  // below zero
  CHECK(value(round(), sensorlink::kTemperature) == -45);
  chip.celsius = 26;

  // It has power only while it is read
  round();
  chip.poweredFor = 0;
  sleepMinutes(60);
  CHECK(chip.poweredFor > 0 && chip.poweredFor < 12 * 40);
  CHECK(earlyReports == 0);

  // Damp for half a day: told at once, and once more when it is over
  chip.percent = 86;
  sleepMinutes(11 * 60);
  CHECK(earlyReports == 0);
  receiverThere = false;
  sleepMinutes(80);
  CHECK(earlyReports > 1);  // it tries again until it is heard
  receiverThere = true;
  sleepMinutes(1);
  earlyReports = 0;
  sleepMinutes(120);
  CHECK(earlyReports == 0);
  CHECK(value(round(), sensorlink::kMouldRisk) == 1);
  chip.percent = 55;
  sleepMinutes(7 * 60);
  CHECK(earlyReports == 1);
  CHECK(value(round(), sensorlink::kMouldRisk) == 0);

  // A wire comes off: after three failed readings it says so, and gives no old numbers
  earlyReports = 0;
  chip.fitted = false;
  sleepMinutes(9);
  CHECK(earlyReports == 0);
  sleepMinutes(8);
  CHECK(earlyReports == 1);
  sensorlink::Report r = round();
  CHECK(value(r, sensorlink::kSensorFault) == 1 && !r.values.find(sensorlink::kTemperature) && !r.values.find(sensorlink::kHumidity));
  chip.fitted = true;
  sleepMinutes(6);
  CHECK(earlyReports == 2 && value(round(), sensorlink::kSensorFault) == 0);
  // Damaged answers are not believed
  chip.damaged = true;
  CHECK(!round().values.find(sensorlink::kTemperature));
  chip.damaged = false;
  round();

  // An empty battery is left alone
  fakeBatteryMv = 3200;
  sleepMinutes(10);
  chip.poweredFor = 0;
  sleepMinutes(60);
  CHECK(chip.poweredFor == 0);

  std::printf(failures_ ? "%d checks failed\n" : "Sketch: all checks passed\n", failures_);
  return failures_ ? EXIT_FAILURE : EXIT_SUCCESS;
}
