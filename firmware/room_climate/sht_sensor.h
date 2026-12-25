// Reads a Sensirion SHT30, SHT31, SHT35, SHT40, SHT41 or SHT45 board, and finds out by itself
// which kind it is. The board gets its power from a pin, so it takes nothing between readings and
// starts afresh each time. The radio uses the XIAO's usual I2C pins, so this speaks I2C on two
// others, slowly and in plain code. The board's own pull-up resistors are needed.
#pragma once
#include <Arduino.h>

#include "climate_logic.h"

class ShtSensor {
 public:
  ShtSensor(uint8_t power, uint8_t clock, uint8_t data) : power_(power), clock_(clock), data_(data) {}

  void begin() { off(); }

  bool read(climate::Reading& out) {
    for (int attempt = 0; attempt < 3; attempt++) {
      // The SHT4x is tried first, because it would take the SHT3x's command for "heat yourself".
      // Once a kind has answered, the other one is not tried any more.
      if (chip_ != climate::Chip::kSht3x && readAs(climate::Chip::kSht4x, out)) return true;
      if (chip_ != climate::Chip::kSht4x && readAs(climate::Chip::kSht3x, out)) return true;
    }
    return false;
  }
  climate::Chip chip() const { return chip_; }

 private:
  bool readAs(climate::Chip chip, climate::Reading& out) {
    for (int i = 0; i < 2; i++) {
      on();
      // The second address is for a board whose ADDR pin is high.
      const bool good = measure(chip, i == 0 ? 0x44 : 0x45, out);
      off();
      if (good) {
        chip_ = chip;
        return true;
      }
    }
    return false;
  }

  bool measure(climate::Chip chip, uint8_t address, climate::Reading& out) {
    const bool four = chip == climate::Chip::kSht4x;
    start();
    // Highest precision: 0xFD for the SHT4x, 0x2400 for the SHT3x
    const bool asked = write(address << 1) && (four ? write(0xFD) : write(0x24) && write(0x00));
    stop();
    if (!asked) return false;
    delay(four ? 10 : 17);
    start();
    if (!write(address << 1 | 1)) {
      stop();
      return false;
    }
    uint8_t answer[6];
    for (int i = 0; i < 6; i++) answer[i] = readByte(i < 5);
    stop();
    return climate::decode(chip, answer, out);
  }

  // ---------- Power ----------

  void on() {
    pinMode(clock_, INPUT);
    pinMode(data_, INPUT);
    digitalWrite(power_, HIGH);
    pinMode(power_, OUTPUT);
    delay(5);
  }
  void off() {
    digitalWrite(power_, LOW);
    pinMode(power_, OUTPUT);
    // The pull-ups hang on the power pin, so all three wires are at 0 V now.
    pinMode(clock_, INPUT_PULLDOWN);
    pinMode(data_, INPUT_PULLDOWN);
    delay(5);
  }

  // ---------- I2C: a wire is pulled to 0 V, or let go ----------

  void low(uint8_t pin) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    delayMicroseconds(5);
  }
  void release(uint8_t pin) {
    pinMode(pin, INPUT);
    delayMicroseconds(5);
  }
  void start() {
    release(data_);
    release(clock_);
    low(data_);
    low(clock_);
  }
  void stop() {
    low(data_);
    release(clock_);
    release(data_);
  }
  bool readBit() {
    release(data_);
    release(clock_);
    const bool bit = digitalRead(data_) == HIGH;
    low(clock_);
    return bit;
  }
  void writeBit(bool bit) {
    if (bit) release(data_);
    else low(data_);
    release(clock_);
    low(clock_);
  }
  // Returns whether the chip acknowledged it.
  bool write(uint8_t byte) {
    for (int i = 7; i >= 0; i--) writeBit(byte >> i & 1);
    return !readBit();
  }
  uint8_t readByte(bool more) {
    uint8_t byte = 0;
    for (int i = 0; i < 8; i++) byte = byte << 1 | readBit();
    writeBit(!more);
    return byte;
  }

  uint8_t power_, clock_, data_;
  climate::Chip chip_ = climate::Chip::kNone;
};
