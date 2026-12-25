// What the room climate sensor works out: numbers from the chip, and whether it has been damp for
// so long that mould may grow. It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace climate {

constexpr uint32_t kMinute = 60000;

// The checksum that Sensirion's chips put after every two bytes.
inline uint8_t crc8(const uint8_t* data, size_t size) {
  uint8_t crc = 0xFF;
  while (size--) {
    crc ^= *data++;
    for (int i = 0; i < 8; i++) crc = crc & 0x80 ? (crc << 1) ^ 0x31 : crc << 1;
  }
  return crc;
}

struct Reading {
  int16_t temperature;  // tenths of a degree
  int16_t humidity;     // tenths of a percent
};

enum class Chip : uint8_t { kNone, kSht3x, kSht4x };

// Rounds a / b, for b > 0.
inline int32_t divide(int32_t a, int32_t b) { return (a + (a < 0 ? -b : b) / 2) / b; }

// Turns the six bytes of an answer into a reading. Both families send temperature and humidity in
// the same way, but count humidity differently. Returns false if the answer is damaged.
inline bool decode(Chip chip, const uint8_t d[6], Reading& out) {
  if (chip == Chip::kNone || crc8(d, 2) != d[2] || crc8(d + 3, 2) != d[5]) return false;
  const int32_t t = d[0] << 8 | d[1], h = d[3] << 8 | d[4];
  out.temperature = static_cast<int16_t>(divide(t * 1750, 65535) - 450);
  int32_t humidity = chip == Chip::kSht4x ? divide(h * 1250, 65535) - 60 : divide(h * 1000, 65535);
  if (humidity < 0) humidity = 0;
  if (humidity > 1000) humidity = 1000;
  out.humidity = static_cast<int16_t>(humidity);
  return true;
}

// Mould needs damp that lasts. This counts damp time up and dry time down at the same pace, so a
// shower or cooking is forgotten, and an open window for half an hour does not start it afresh.
class DampClock {
 public:
  // limit in tenths of a percent, needed: how long it may be damp. Times are millis().
  void read(int16_t humidity, uint32_t now, int16_t limit, uint32_t needed) {
    if (started_) {
      uint32_t passed = now - readAt_;
      if (passed > kLongestStep) passed = kLongestStep;  // do not guess about a gap
      if (damp_) damp_ms_ += passed;
      else damp_ms_ = damp_ms_ > passed ? damp_ms_ - passed : 0;
    }
    if (damp_ms_ > needed) damp_ms_ = needed;
    if (damp_ms_ >= needed) risk_ = true;
    else if (damp_ms_ <= needed / 2) risk_ = false;
    started_ = true;
    readAt_ = now;
    damp_ = humidity > limit;
  }
  bool risk() const { return risk_; }
  uint32_t dampMinutes() const { return damp_ms_ / kMinute; }

 private:
  static constexpr uint32_t kLongestStep = 15 * kMinute;
  bool started_ = false, damp_ = false, risk_ = false;
  uint32_t readAt_ = 0, damp_ms_ = 0;
};

}  // namespace climate
