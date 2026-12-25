// Room climate sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a Sensirion SHT3x or SHT4x board. It reads
// temperature and humidity every five minutes and warns when it has been damp for so long that
// mould may grow. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor
// product shares.
#include "climate_logic.h"
#include "sensor_node.h"
#include "sht_sensor.h"

// The board's VIN. Cut the XIAO's D0 pin before the radio board goes on (see the README), or the
// radio board's 10 kOhm resistor drains the battery while this pin is low.
constexpr uint8_t PIN_POWER = D0;
constexpr uint8_t PIN_CLOCK = D6;  // SCL
constexpr uint8_t PIN_DATA = D7;   // SDA

constexpr uint8_t FAULT_AFTER = 3;  // failed readings in a row, so that one bad moment is no fault

ShtSensor sensor(PIN_POWER, PIN_CLOCK, PIN_DATA);
climate::DampClock damp;
climate::Reading latest;
bool haveReading = false;  // the last try worked
uint8_t failures = 0;
bool triedOnce = false;
uint32_t triedAt = 0;
bool measuredRisk = false, measuredFault = false;  // what the report that is on its way says
bool toldRisk = false, toldFault = false;          // what the last report that arrived said

int16_t dampLimit() {
  const int32_t percent = setting(sensorlink::kThreshold);
  return static_cast<int16_t>((percent < 30 ? 30 : percent > 100 ? 100 : percent) * 10);
}

void sample() {
  haveReading = sensor.read(latest);
  triedAt = millis();
  triedOnce = true;
  if (!haveReading) {
    if (failures < FAULT_AFTER) failures++;
    return;
  }
  failures = 0;
  damp.read(latest.humidity, triedAt, dampLimit(), setting(sensorlink::kAlarmDelayMin) * climate::kMinute);
}

bool faulty() { return failures >= FAULT_AFTER; }

// ---------- What sensor_node.h asks for ----------

void prepareSensor() { sensor.begin(); }

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  if (!triedOnce || millis() - triedAt >= SAMPLE_EVERY_MS) {
    if (readBatteryMv() < BATTERY_STOP_MV) triedAt = millis();  // look again later
    else sample();
  }
  return damp.risk() != toldRisk || faulty() != toldFault;
}

void measure(sensorlink::Report& report, float) {
  sample();
  if (haveReading) {
    // The receiver takes the first value as the main one.
    report.values.add(sensorlink::kTemperature, latest.temperature + setting(sensorlink::kOffset));
    report.values.add(sensorlink::kHumidity, latest.humidity);
  }
  measuredRisk = damp.risk();
  measuredFault = faulty();
  report.values.add(sensorlink::kMouldRisk, measuredRisk);
  report.values.add(sensorlink::kSensorFault, measuredFault);
}

void reported(bool delivered) {
  if (!delivered) return;
  toldRisk = measuredRisk;
  toldFault = measuredFault;
}

void setup() { beginNode(); }
void loop() { runNode(); }
