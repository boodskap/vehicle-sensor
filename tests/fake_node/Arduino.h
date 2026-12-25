// Just enough of Arduino to run the sketch on a computer. Time passes only in the two delays. The two
// wires D6 and D7 lead to a pretend MMC5983MA, see fake_chip.h.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
extern double fakeSeconds;  // the same time, but it never goes back to 0
void fakePin(uint8_t pin, bool pulledLow);
bool fakeLevel(uint8_t pin);
extern uint8_t fakeOut[16], fakeMode[16];
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; fakeSeconds += ms / 1000.0; }
// Talking to the chip takes time too: the board adds a little to every wait.
inline void delayMicroseconds(uint32_t us) {
  static double rest = 0;
  const double ms = (us + 1) / 1000.0;
  fakeSeconds += ms / 1000;
  rest += ms;
  if (rest >= 1) { fakeMs++; rest -= 1; }
}
inline void pinMode(uint8_t pin, uint8_t mode) { fakeMode[pin] = mode; fakePin(pin, mode == OUTPUT && !fakeOut[pin]); }
inline void digitalWrite(uint8_t pin, uint8_t level) { fakeOut[pin] = level; fakePin(pin, fakeMode[pin] == OUTPUT && !level); }
inline int digitalRead(uint8_t pin) { return fakeLevel(pin) ? HIGH : LOW; }
