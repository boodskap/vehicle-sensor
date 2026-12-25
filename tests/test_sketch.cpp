// Runs the sketch itself against a pretend chip and pretend cars. Runs on a computer: tests/run.sh
#include <cstdio>

#include "fake_chip.h"
#include "vehicle_sensor.ino"

uint32_t fakeMs = 0;
double fakeSeconds = 0;
uint8_t fakeOut[16], fakeMode[16];
uint16_t fakeBatteryMv = 4000;
int32_t fakeSensitivity = -1;
FakeChip chip;
void fakePin(uint8_t pin, bool pulledLow) { if (pin == D6 || pin == D7) chip.wire(pin == D6, pulledLow); }
bool fakeLevel(uint8_t pin) { return chip.level(pin == D6); }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
}
// Sleeps as sensor_node.h does, and sends an early report no sooner than 5 s after the last.
static uint32_t roundAt = 0;
static void sleepMs(uint32_t ms) {
  const double end = fakeSeconds + ms / 1000.0;
  while (fakeSeconds < end) {
    if (reportNow() && millis() - roundAt >= 5000) {
      early++;
      round();
      roundAt = millis();
    }
    CHECK(fakeMode[D6] != OUTPUT && fakeMode[D7] != OUTPUT);  // both wires let go, or they drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static bool says(int vehicle, int count, int fault) {
  return last.values.get(sensorlink::kVehicle, -1) == vehicle && last.values.get(sensorlink::kCount, -1) == count &&
         last.values.get(sensorlink::kSensorFault, -1) == fault;
}

// The field beside a car that drives past, or stops at x = 0: a magnetic dipole of 200 A m2 (from
// J. H. Marshall's measurements of 1978), side metres from the pod. At 1 m it is about 200 mG.
static const float kX = 380, kY = 40, kZ = 120;
static void carAt(float x, float side, float moment = 200) {
  const float r2 = x * x + side * side, r5 = powf(r2, 2.5f), k = moment;  // mG, with 1e-7 T = 1 mG
  const float dot = x * 0.6f + side * 0.3f;  // the car's moment points somewhat along and down
  chip.x = kX + k * (3 * x * dot / r5 - 0.6f / powf(r2, 1.5f));
  chip.y = kY + k * (3 * side * dot / r5 - 0.3f / powf(r2, 1.5f));
  chip.z = kZ + k * (-0.74f / powf(r2, 1.5f));
}
static void noCar() { chip.x = kX, chip.y = kY, chip.z = kZ; }
static void carDrives(float from, float to, float side, float metresPerSecond, float moment = 200) {
  const float way = to > from ? 1 : -1;
  for (float x = from; (to - x) * way > 0; x += way * metresPerSecond * 0.5f) {
    carAt(x, side, moment);
    sleepMs(500);
  }
  carAt(to, side, moment);
}

int main() {
  setup();
  round();
  CHECK(says(-1, 0, 0));  // still learning the empty drive
  // The person who fitted it walks off with a steel ladder
  chip.y = kY + 60;
  sleepMs(60000);
  noCar();
  sleepMs(6 * 60000);
  CHECK(early == 1 && says(0, 0, 0));
  sleepMs(24 * 3600000);
  CHECK(early == 1);

  // The whole reading: with the chip's own error and 50 Hz taken away
  Field f;
  CHECK(magnet.read(f) && fabsf(f.x - kX) < 2 && fabsf(f.y - kY) < 2 && fabsf(f.z - kZ) < 2);
  chip.mains = 100;
  float worst = 0;
  for (int i = 0; i < 200; i++) {
    CHECK(magnet.read(f));
    if (fabsf(f.x - kX) > worst) worst = fabsf(f.x - kX);
    delay(503);
  }
  std::printf("100 mG of 50 Hz beside it reads as %.1f mG\n", worst);
  CHECK(worst < 7);
  chip.mains = 0;
  sleepMs(60000);

  // A car comes in at 7 km/h, 1.9 m from its middle to the pod, and parks
  early = 0;
  carDrives(-15, 0, 1.9f, 2);
  sleepMs(10000);
  CHECK(early == 1 && says(1, 1, 0));
  // It stays for two days, while the field drifts by a few milligauss
  sleepMs(24 * 3600000);
  CHECK(early == 1);
  chip.x += 4;
  sleepMs(24 * 3600000);
  CHECK(early == 1 && says(1, 1, 0));
  carDrives(0, -15, 1.9f, 2);
  noCar();
  sleepMs(20000);
  CHECK(early == 2 && says(0, 1, 0));

  // How fast may a car pass? At 20 km/h it must be told.
  early = 0;
  int caught = 0;
  for (int i = 0; i < 20; i++) {
    carDrives(-15 + 0.1f * i, 15, 1.9f, 5.6f);
    noCar();
    sleepMs(300000);
  }
  caught = drive.count() - 1;
  std::printf("20 km/h, 1.9 m: %d of 20 cars noticed\n", caught);
  CHECK(caught == 20 && says(0, 21, 0));

  // How far away? Printed for the README.
  for (int s = 4; s <= 10; s++) {
    fakeSensitivity = s;
    float reach = 0;
    for (float side = 1; side < 6; side += 0.1f) {
      const uint32_t before = drive.count();
      carDrives(-15, 15, side, 1.4f);
      noCar();
      sleepMs(30000);
      if (drive.count() == before) break;
      reach = side;
    }
    std::printf("sensitivity %d: a car is noticed up to %.1f m from its middle\n", s, reach);
    CHECK(reach > 1);
  }
  fakeSensitivity = -1;
  sleepMs(3600000);

  // A bicycle (a hundredth of a car) at 1 m is not a car
  uint32_t before = drive.count();
  carDrives(-10, 10, 1, 2, 2);
  noCar();
  sleepMs(10000);
  CHECK(drive.count() == before);

  // One bad measurement is not a car either, also not while the chip's own error is measured
  for (int i = 0; i < 600; i++) {
    chip.spike = 300;
    sleepMs(3100);
  }
  CHECK(drive.count() == before);

  // Nor is a power cable that is switched on, in half an hour of measuring that error
  chip.mains = 100;
  sleepMs(30 * 60000);
  CHECK(drive.count() == before && !drive.isThere());
  chip.mains = 0;
  sleepMs(60000);
  CHECK(drive.count() == before && !drive.isThere());

  // The day warms up: 20 mG in six hours is followed
  for (int i = 0; i < 360; i++) {
    chip.z += 20.0f / 360;
    sleepMs(60000);
  }
  CHECK(drive.count() == before && !drive.isThere());
  for (int i = 0; i < 360; i++) {
    chip.z -= 20.0f / 360;
    sleepMs(60000);
  }
  CHECK(drive.count() == before && !drive.isThere());

  // A car that stands for more than three days becomes part of the drive. When it leaves,
  // that is told as one more vehicle, and then everything is as before.
  carDrives(-15, 0, 1.9f, 2);
  sleepMs(10000);
  CHECK(says(1, before + 1, 0));
  sleepMs(3 * 24 * 3600000 + 60000);
  CHECK(says(0, before + 1, 0));
  carDrives(0, 15, 1.9f, 2);
  noCar();
  sleepMs(60000);
  CHECK(says(0, before + 2, 0));
  carDrives(-15, 0, 1.9f, 2);
  sleepMs(10000);
  CHECK(says(1, before + 3, 0));
  carDrives(0, 15, 1.9f, 2);
  noCar();
  sleepMs(60000);
  CHECK(says(0, before + 3, 0));

  // The receiver was off: the count tells it afterwards
  receiverThere = false;
  carDrives(-15, 15, 1.9f, 2);
  noCar();
  sleepMs(60000);
  receiverThere = true;
  sleepMs(6 * 60000);
  CHECK(says(0, before + 4, 0));

  // Cable off, and on again
  sleepMs(3600000);
  early = 0;
  chip.there = false;
  sleepMs(20000);
  CHECK(early == 1 && says(-1, before + 4, 1));
  sleepMs(3600000);
  CHECK(early == 1);
  chip.there = true;
  sleepMs(70000);
  CHECK(early == 2 && says(0, before + 4, 0));

  // A chip that answers but feels nothing, and a magnet on the pod
  chip.dead = true;
  sleepMs(5 * 60000);
  CHECK(says(-1, last.values.get(sensorlink::kCount, -1), 1));
  chip.dead = false;
  sleepMs(20 * 60000);
  CHECK(last.values.get(sensorlink::kSensorFault, -1) == 0);
  chip.z = 7900;
  sleepMs(5 * 60000);
  CHECK(last.values.get(sensorlink::kSensorFault, -1) == 1);
  noCar();
  sleepMs(20 * 60000);
  CHECK(last.values.get(sensorlink::kSensorFault, -1) == 0 && !drive.isThere());

  // An empty battery sends nothing and leaves the chip alone
  fakeBatteryMv = 3200;
  sleepMs(61000);
  early = 0;
  const int measured = chip.measurements;
  carAt(0, 1.5f);
  sleepMs(600000);
  CHECK(early == 0 && chip.measurements == measured);
  noCar();
  fakeBatteryMv = 4000;
  sleepMs(120000);

  // The board's clock goes back to 0 at 4194303999 ms, also with a car there
  carDrives(-15, 0, 1.9f, 2);
  sleepMs(60000);
  CHECK(drive.isThere());
  fakeMs = 4194303000u;
  sleepMs(500);
  fakeMs = 0;
  roundAt = 0;
  early = 0;
  sleepMs(120000);
  CHECK(early == 0 && drive.isThere());
  carDrives(0, 15, 1.9f, 2);
  noCar();
  sleepMs(60000);
  CHECK(says(0, drive.count(), 0));

  // A drive as busy as a street: twelve reports, then one every five minutes, and the count has all
  sleepMs(3600000);
  before = drive.count();
  early = 0;
  for (int i = 0; i < 480; i++) {
    carDrives(-10, 10, 1.9f, 4);
    noCar();
    sleepMs(55000);
  }
  std::printf("%lu cars in 8 hours: %d early reports\n", static_cast<unsigned long>(drive.count() - before), early);
  CHECK(drive.count() - before == 480 && early <= 12 + 8 * 12 + 2);
  sleepMs(11 * 60000);
  CHECK(says(0, before + 480, 0));

  std::printf(failures ? "%d checks failed\n" : "All vehicle sensor checks passed\n", failures);
  return failures != 0;
}
