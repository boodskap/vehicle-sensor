// Decides from the magnetic field whether a vehicle is there. A car is a lot of steel, which bends
// the Earth's field around it. So the watch remembers the field of the empty drive, and looks how
// far the field is from that. It knows nothing about the radio.
#pragma once
#include <stdint.h>

#include "mmc5983.h"

class VehicleWatch {
 public:
  // How long it learns the empty drive after power-up. Long enough to put the tools away.
  static constexpr uint32_t kLearnMs = 5 * 60000UL;
  // A change that has stood still for this long is taken for part of the drive: a new flower pot
  // with a steel frame, or a sensor that was knocked. A car that is parked for longer is then no
  // longer told either. The field without it is remembered, so its leaving is told as one more
  // vehicle that comes and goes.
  static constexpr uint32_t kGetUsedToMs = 3 * 24 * 3600000UL;
  static constexpr int kQuietLooks = 10;  // looks without the vehicle until it counts as gone

  // The change in milligauss that counts as a vehicle, for a sensitivity of 1 to 10. The sensor's
  // own noise is about 1, and a bicycle or a spade close by can make several.
  static float limitFor(int32_t sensitivity) {
    static const float limits[10] = {120, 85, 60, 42, 30, 20, 14, 10, 7, 5};
    return limits[sensitivity < 1 ? 0 : sensitivity > 10 ? 9 : sensitivity - 1];
  }

  // Takes in one look at the field. stepMs: the time since the look before.
  void look(const Field& now, float limit, uint32_t stepMs) {
    if (!known_) return learn(now, stepMs);
    if (there_) stay(now, limit, stepMs);
    else wait(now, limit, stepMs);
  }

  bool known() const { return known_; }  // false while it still learns the empty drive
  // The last look saw something new, and one more look is needed to be sure of it.
  bool unsure() const { return known_ && !there_ && (near_ & 1); }
  bool isThere() const { return there_; }
  uint32_t count() const { return count_; }  // arrivals since power-up

 private:
  static void follow(Field& slow, const Field& now, uint32_t stepMs, float overMs) {
    const float share = stepMs < overMs ? stepMs / overMs : 1;
    slow.x += (now.x - slow.x) * share;
    slow.y += (now.y - slow.y) * share;
    slow.z += (now.z - slow.z) * share;
  }

  void learn(const Field& now, uint32_t stepMs) {
    if (learntMs_ == 0) empty_ = now;
    follow(empty_, now, stepMs, 10000);
    learntMs_ += stepMs > 0 ? stepMs : 1;
    known_ = learntMs_ >= kLearnMs;
  }

  void wait(const Field& now, float limit, uint32_t stepMs) {
    if (hasEarlier_ && isBack(now, limit)) return;
    const bool near = apart(now, empty_) >= limit;
    near_ = (near_ << 1 | near) & 7;
    if (near_ == 3 || near_ == 5 || near_ == 6 || near_ == 7) {  // two looks out of three
      there_ = true;
      count_++;
      quiet_ = 0;
      still_ = now;
      stillMs_ = 0;
    } else if (!near) {
      // The Earth's field and the sensor drift a little over the day.
      follow(empty_, now, stepMs, 5 * 60000.0f);
    }
  }

  void stay(const Field& now, float limit, uint32_t stepMs) {
    quiet_ = apart(now, empty_) < limit * 0.6f ? quiet_ + 1 : 0;
    if (quiet_ >= kQuietLooks) return gone();
    if (hasEarlier_ && isBack(now, limit)) return;
    if (apart(now, still_) >= limit / 2) {
      still_ = now;
      stillMs_ = 0;
    } else {
      stillMs_ += stepMs;
    }
    if (stillMs_ < kGetUsedToMs) return;
    if (!hasEarlier_) earlier_ = empty_;
    hasEarlier_ = true;
    back_ = 0;
    empty_ = now;
    gone();
  }

  // The car that it had got used to has driven away: back to the drive without it.
  bool isBack(const Field& now, float limit) {
    back_ = apart(now, earlier_) < limit * 0.6f ? back_ + 1 : 0;
    if (back_ < kQuietLooks) return false;
    empty_ = earlier_;
    hasEarlier_ = false;
    gone();
    return true;
  }

  void gone() {
    there_ = false;
    near_ = 0;
  }

  bool known_ = false, there_ = false, hasEarlier_ = false;
  uint8_t near_ = 0;  // the last three looks, one bit each
  int quiet_ = 0, back_ = 0;
  uint32_t count_ = 0, learntMs_ = 0, stillMs_ = 0;
  Field empty_ = {0, 0, 0}, earlier_ = {0, 0, 0}, still_ = {0, 0, 0};
};
