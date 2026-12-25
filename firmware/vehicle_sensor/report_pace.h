// Keeps a busy drive from emptying the battery and filling the air with reports.
// Twelve early reports may go out in quick succession, then one every five minutes. Nothing is
// lost: the next report has the latest state and the count of all vehicles.
#pragma once
#include <Arduino.h>
#include <stdint.h>

class ReportPace {
 public:
  static constexpr uint32_t kMostSaved = 12, kOneMoreAfterMs = 5 * 60000UL;

  // Whether an early report may go out now.
  bool ready() {
    const uint32_t now = millis();
    const uint32_t more = (now - countedAt_) / kOneMoreAfterMs;
    countedAt_ += more * kOneMoreAfterMs;
    saved_ = more < kMostSaved - saved_ ? saved_ + more : kMostSaved;
    return saved_ > 0;
  }

  // Call this when an early report has gone out.
  void used() {
    if (saved_ == kMostSaved) countedAt_ = millis();
    if (saved_ > 0) saved_--;
  }

 private:
  uint32_t saved_ = kMostSaved, countedAt_ = 0;
};
