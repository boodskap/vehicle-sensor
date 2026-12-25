// Reads a MEMSIC MMC5983MA magnetic sensor board. The radio uses the XIAO's usual I2C pins, so
// this speaks I2C on two others, slowly and in plain code, which also suits a cable of up to 1 m.
// Between readings the chip sleeps by itself and takes about 1 uA.
#pragma once
#include <Arduino.h>
#include <math.h>
#include <stdint.h>

// A magnetic field in milligauss. The Earth's is about 250 to 650.
struct Field {
  float x, y, z;
};
inline float strength(const Field& f) { return sqrtf(f.x * f.x + f.y * f.y + f.z * f.z); }
inline float apart(const Field& a, const Field& b) { return strength({a.x - b.x, a.y - b.y, a.z - b.z}); }

class Mmc5983 {
 public:
  Mmc5983(uint8_t clock, uint8_t data) : clock_(clock), data_(data) {}

  // Starts the chip afresh. False: no such chip answers.
  bool begin() {
    centred_ = false;
    release(clock_);
    release(data_);
    // Nine clocks free the data wire, should the chip have been stopped in the middle of a byte.
    for (int i = 0; i < 9; i++) {
      low(clock_);
      release(clock_);
    }
    stop();
    uint8_t id = 0;
    if (!writeRegister(kControl1, kRestart)) return false;
    delay(15);
    return readRegisters(kProductId, &id, 1) && id == 0x30 && writeRegister(kControl1, kTwoMs) && centre();
  }

  // Finds the chip's own error, which drifts with the temperature, by turning its sensing direction
  // around and back. It also wipes out what a strong magnet left behind. Do it every minute or so.
  // One bad measurement here would shift every reading until the next time, which looks like a car.
  // So an error that differs from the last one only counts when a second try finds it again.
  bool centre() {
    Field last = error_;
    bool compare = centred_;
    for (int i = 0; i < 4; i++) {
      Field found;
      if (!findError(found)) return false;
      if (compare && apart(found, last) < kSameError) {
        error_ = found;
        centred_ = true;
        return true;
      }
      last = found;
      compare = true;
    }
    return centred_;  // no two tries agree, as when a car is just passing: keep the error from before
  }

  // The field now
  bool read(Field& out) {
    if (!measureTwice(out)) return false;
    out = {out.x - error_.x, out.y - error_.y, out.z - error_.z};
    return true;
  }

 private:
  static constexpr uint8_t kAddress = 0x30, kStatus = 0x08, kControl0 = 0x09, kControl1 = 0x0A, kProductId = 0x2F;
  static constexpr uint8_t kMeasure = 0x01, kTurnForth = 0x08, kTurnBack = 0x10;  // in control 0
  static constexpr uint8_t kTwoMs = 0x02, kRestart = 0x80;                        // in control 1
  static constexpr uint32_t kMeasureMs = 4;  // a measurement takes 2 ms, and delay() can be short by one
  static constexpr float kPerMilligauss = 16.384f;

  static constexpr float kSameError = 3;     // milligauss, a few times the chip's noise

  bool findError(Field& out) {
    Field back, forth;
    if (!writeRegister(kControl0, kTurnBack)) return false;
    delay(1);
    if (!measureTwice(back)) return false;
    if (!writeRegister(kControl0, kTurnForth)) return false;
    delay(1);
    if (!measureTwice(forth)) return false;
    out = {(back.x + forth.x) / 2, (back.y + forth.y) / 2, (back.z + forth.z) / 2};
    return true;
  }

  // The mean of two measurements half a mains cycle (10 ms) apart, so that the 50 Hz field of a
  // power cable cancels out.
  bool measureTwice(Field& out) {
    Field first, second;
    // About 2 ms of talking to the chip make up the rest of the 10 ms.
    if (!measure(first, 8) || !measure(second, kMeasureMs)) return false;
    out = {(first.x + second.x) / 2, (first.y + second.y) / 2, (first.z + second.z) / 2};
    return true;
  }

  bool measure(Field& out, uint32_t waitMs) {
    if (!writeRegister(kControl0, kMeasure)) return false;
    delay(waitMs);
    uint8_t b[9];  // the three values, the temperature and the status
    if (!readRegisters(0, b, sizeof(b)) || !(b[kStatus] & 1)) return false;
    out.x = value(b[0], b[1], b[6] >> 6);
    out.y = value(b[2], b[3], b[6] >> 4 & 3);
    out.z = value(b[4], b[5], b[6] >> 2 & 3);
    return true;
  }
  static float value(uint8_t high, uint8_t middle, uint8_t lowest) {
    const int32_t counts = static_cast<int32_t>(high) << 10 | static_cast<int32_t>(middle) << 2 | lowest;
    return static_cast<float>(counts - 131072) / kPerMilligauss;
  }

  bool writeRegister(uint8_t name, uint8_t content) {
    start();
    const bool good = write(kAddress << 1) && write(name) && write(content);
    stop();
    return good;
  }
  bool readRegisters(uint8_t first, uint8_t* out, size_t count) {
    start();
    bool good = write(kAddress << 1) && write(first);
    if (good) {
      start();
      good = write(kAddress << 1 | 1);
      for (size_t i = 0; good && i < count; i++) out[i] = readByte(i + 1 < count);
    }
    stop();
    return good;
  }

  // ---------- I2C: a wire is pulled to 0 V, or let go ----------

  void low(uint8_t pin) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    delayMicroseconds(3);
  }
  void release(uint8_t pin) {
    pinMode(pin, INPUT_PULLUP);  // helps the board's own pull-up resistors along the cable
    delayMicroseconds(3);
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

  const uint8_t clock_, data_;
  Field error_ = {0, 0, 0};
  bool centred_ = false;  // whether error_ has been found since the chip was started
};
