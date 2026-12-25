// A pretend MMC5983MA that listens to the two wires as the real chip does, after its data sheet
// (Rev A, 2019). It has an error of its own, which turning the sensing direction shows up, it
// feels the 50 Hz of a mains cable, and it is not ready before 2 ms have passed.
#pragma once
#include <cstdlib>

#include "Arduino.h"

struct FakeChip {
  bool there = true, dead = false;
  float x = 380, y = 40, z = 120;       // field, milligauss
  float mains = 0;                      // 50 Hz on top of it
  float error[3] = {90, -200, 45};
  float noise = 0.8f;
  float spike = 0;                      // in the next measurement only
  int measurements = 0, turns = 0;

  void wire(bool isClock, bool pulledLow) {
    (isClock ? masterClockLow : masterDataLow) = pulledLow;
    const bool clock = !masterClockLow, data = !masterDataLow && !holding;
    if (clock && wasClock && data != wasData) data ? stop() : start();
    if (clock && !wasClock) rise(data);
    if (!clock && wasClock) fall();
    wasClock = clock;
    wasData = !masterDataLow && !holding;
  }
  bool level(bool isClock) const { return isClock ? !masterClockLow : !masterDataLow && !holding; }

 private:
  enum Phase { kIdle, kAddress, kRegister, kWrite, kRead };
  bool masterClockLow = false, masterDataLow = false, holding = false, wasClock = true, wasData = true;
  Phase phase = kIdle;
  int bit = 0;
  uint8_t shift = 0, pointer = 0, bandwidth = 0, regs[9] = {};
  bool masterMore = false, forth = true, measuring = false;
  double startedAt = 0;

  void start() { phase = kAddress; bit = 0; shift = 0; holding = false; }
  void stop() { phase = kIdle; holding = false; }
  uint8_t content(uint8_t name) {
    if (name == 0x2F) return 0x30;
    if (name == 8) return measuring && fakeSeconds - startedAt >= (bandwidth == 2 ? 0.002 : 0.008) ? 1 : 0;
    return name < 8 ? regs[name] : 0;  // the control registers can't be read
  }
  void rise(bool data) {
    if (phase == kIdle) return;
    if (bit < 8) shift = shift << 1 | data;
    else if (phase == kRead) masterMore = !data;
    bit++;
  }
  void fall() {
    if (phase == kIdle) return;
    if (bit == 8) {  // time to say yes
      holding = false;
      if (phase == kRead) return;
      if (phase == kAddress) { if (!there || shift >> 1 != 0x30) { phase = kIdle; return; } }
      holding = true;
      return;
    }
    if (bit == 9) {
      holding = false;
      bit = 0;
      if (phase == kAddress) phase = shift & 1 ? kRead : kRegister;
      else if (phase == kRegister) { pointer = shift; phase = kWrite; }
      else if (phase == kWrite) obey(pointer++, shift);
      else if (phase == kRead) { pointer++; if (!masterMore) { phase = kIdle; return; } }
      shift = 0;
    }
    if (phase == kRead) holding = !(content(pointer) >> (7 - bit) & 1);
  }
  void obey(uint8_t name, uint8_t v) {
    if (name == 0x0A) { bandwidth = v & 3; if (v & 0x80) { measuring = false; forth = true; } }
    if (name != 0x09) return;
    if (v & 0x08) { forth = true; turns++; }
    if (v & 0x10) { forth = false; turns++; }
    if (v & 0x01) { measuring = true; startedAt = fakeSeconds; measurements++; sample(); spike = 0; }
  }
  void sample() {
    const float now[3] = {x, y, z}, hum = mains * static_cast<float>(sin(2 * M_PI * 50 * fakeSeconds + 1));
    regs[6] = 0;
    for (int i = 0; i < 3; i++) {
      const float n = noise * (std::rand() % 2001 - 1000) / 1000.0f;
      const float seen = dead ? error[i] : (forth ? 1 : -1) * (now[i] + hum) + spike + error[i] + n;
      long counts = lroundf(seen * 16.384f) + 131072;
      if (counts < 0) counts = 0;
      if (counts > 262143) counts = 262143;
      regs[2 * i] = counts >> 10;
      regs[2 * i + 1] = counts >> 2;
      regs[6] |= (counts & 3) << (6 - 2 * i);
    }
  }
};
