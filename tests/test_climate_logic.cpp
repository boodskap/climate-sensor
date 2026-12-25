// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/room_climate/climate_logic.h"

using namespace climate;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool answer(Chip chip, uint16_t t, uint16_t h, Reading& r, int damage = -1) {
  uint8_t d[6] = {uint8_t(t >> 8), uint8_t(t), 0, uint8_t(h >> 8), uint8_t(h), 0};
  d[2] = crc8(d, 2);
  d[5] = crc8(d + 3, 2);
  if (damage >= 0) d[damage] ^= 4;
  return decode(chip, d, r);
}

struct Bench {
  DampClock clock;
  uint32_t now;
  explicit Bench(uint32_t start = 0) : now(start) {}
  // One reading every five minutes, as in the sketch
  void hold(int16_t humidity, int minutes) {
    for (int i = 0; i < minutes; i += 5) {
      clock.read(humidity, now, 750, 720 * kMinute);
      now += 5 * kMinute;
    }
  }
};

int main() {
  // Example from the chips' data sheets
  const uint8_t beef[2] = {0xBE, 0xEF};
  CHECK(crc8(beef, 2) == 0x92);

  Reading r;
  CHECK(answer(Chip::kSht3x, 0, 0, r) && r.temperature == -450 && r.humidity == 0);
  CHECK(answer(Chip::kSht3x, 65535, 65535, r) && r.temperature == 1300 && r.humidity == 1000);
  CHECK(answer(Chip::kSht3x, 26214, 32768, r) && r.temperature == 250 && r.humidity == 500);
  CHECK(answer(Chip::kSht4x, 26214, 32768, r) && r.temperature == 250 && r.humidity == 565);
  CHECK(answer(Chip::kSht4x, 26214, 0, r) && r.humidity == 0);         // -6 % means 0
  CHECK(answer(Chip::kSht4x, 26214, 65535, r) && r.humidity == 1000);  // 119 % means 100
  for (int i = 0; i < 6; i++) CHECK(!answer(Chip::kSht3x, 26214, 32768, r, i));
  CHECK(!answer(Chip::kNone, 26214, 32768, r));

  {  // An hour of cooking in a dry kitchen, every day
    Bench b;
    for (int day = 0; day < 10; day++) {
      b.hold(550, 23 * 60);
      b.hold(900, 60);
      CHECK(!b.clock.risk());
    }
    CHECK(b.clock.dampMinutes() <= 60);
  }
  {  // A wet week. An open window for half an hour delays the warning but does not reset it
    Bench b;
    b.hold(850, 6 * 60);
    b.hold(600, 30);
    b.hold(850, 6 * 60);
    CHECK(!b.clock.risk());
    b.hold(850, 65);
    CHECK(b.clock.risk());
    b.hold(850, 7 * 24 * 60);
    CHECK(b.clock.risk() && b.clock.dampMinutes() == 720);
    // It ends after six dry hours, however long the damp lasted
    b.hold(650, 5 * 60 + 50);
    CHECK(b.clock.risk());
    b.hold(650, 20);
    CHECK(!b.clock.risk());
  }
  {  // Exactly at the limit is not damp
    Bench b;
    b.hold(750, 24 * 60);
    CHECK(b.clock.dampMinutes() == 0);
  }
  {  // A gap in the readings is not taken for damp time
    Bench b;
    b.hold(850, 10);
    b.now += 600 * kMinute;
    b.hold(850, 5);
    CHECK(b.clock.dampMinutes() <= 20);
  }
  {  // The clock starting again after 49 days changes nothing
    Bench b(0u - 300 * kMinute);
    b.hold(850, 730);
    CHECK(b.clock.risk());
  }
  {  // A shorter time set later counts at once
    Bench b;
    b.hold(850, 180);
    b.clock.read(850, b.now, 750, 60 * kMinute);
    CHECK(b.clock.risk());
  }

  std::printf(failures ? "%d checks failed\n" : "Climate logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
