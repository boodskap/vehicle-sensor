// Solar vehicle sensor: Seeed XIAO nRF52840 + Wio-SX1262 + an MMC5983MA magnetic sensor board. It
// tells the home receiver or a LoRaWAN gateway at once when a car comes or goes. Deciding what is a
// car is in vehicle_watch.h, and reading the magnetic sensor in mmc5983.h. Sleeping, radio, LoRaWAN
// and settings are in sensor_node.h, which every sensor product shares.
// It is a notice, not a safety device: never let it move a gate or a barrier.
#include "sensor_node.h"

#include "mmc5983.h"
#include "report_pace.h"
#include "vehicle_watch.h"

Mmc5983 magnet(D6, D7);  // SCL, SDA
VehicleWatch drive;
ReportPace pace;

constexpr uint32_t CHECK_EVERY_MS = 60000;
constexpr int BAD_LOOKS = 10;    // failed looks in a row until the sensor counts as broken
constexpr int BAD_CHECKS = 3;    // the same for the check that is made every minute
constexpr float LEAST_FIELD = 50, MOST_FIELD = 7000;  // milligauss: the Earth's field is always there

struct State {
  bool known, there, fault;
  uint32_t count;
  bool operator==(const State& o) const { return known == o.known && there == o.there && fault == o.fault && count == o.count; }
};
State told = {false, false, false, 0}, onItsWay = told;
bool everTold = false, askedEarly = false;
int badLooks = BAD_LOOKS, badChecks = 0;  // broken until it has worked once
bool started = false, batteryEmpty = false;
uint32_t lookedAt = 0, checkedAt = 0;

bool broken() { return badLooks >= BAD_LOOKS || badChecks >= BAD_CHECKS; }
State state() { return {drive.known(), drive.isThere(), broken(), drive.count()}; }

// Once a minute: is there charge left, and is the magnetic sensor well?
void check() {
  checkedAt = millis();
  batteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
  if (batteryEmpty) return;
  // After a fault it starts the chip afresh, in case only its cable was loose.
  started = started && !broken() ? magnet.centre() : magnet.begin();
  Field field;
  // No field at all means a dead chip, and a huge one a magnet that sticks to the pod.
  const bool good = started && magnet.read(field) && strength(field) >= LEAST_FIELD && strength(field) <= MOST_FIELD;
  badChecks = good ? 0 : badChecks < BAD_CHECKS ? badChecks + 1 : BAD_CHECKS;
}

void look() {
  static bool first = true;
  if (first || millis() - checkedAt >= CHECK_EVERY_MS) check();
  const uint32_t now = millis();
  // The limit is for the jump that the board's clock makes every seven weeks.
  uint32_t step = first ? 0 : now - lookedAt;
  if (step > CHECK_EVERY_MS) step = CHECK_EVERY_MS;
  first = false;
  lookedAt = now;
  if (batteryEmpty) return;
  Field field;
  if (!started || !magnet.read(field)) {
    if (badLooks < BAD_LOOKS) badLooks++;
    return;
  }
  badLooks = 0;
  if (broken()) return;
  const float limit = VehicleWatch::limitFor(setting(sensorlink::kSensitivity));
  drive.look(field, limit, step);
  // Something came near: look again at once, because a fast car is gone before the next look.
  for (int i = 0; i < 2 && drive.unsure(); i++) {
    delay(50);
    if (magnet.read(field)) drive.look(field, limit, 50);
  }
}

void prepareSensor() {}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  askedEarly = !batteryEmpty && (!everTold || !(state() == told)) && pace.ready();
  return askedEarly;
}

void measure(sensorlink::Report& report, float) {
  look();
  onItsWay = state();
  if (onItsWay.known && !onItsWay.fault) report.values.add(sensorlink::kVehicle, onItsWay.there);
  report.values.add(sensorlink::kCount, onItsWay.count);
  report.values.add(sensorlink::kSensorFault, onItsWay.fault);
}

void reported(bool delivered) {
  if (!delivered) return;  // sensor_node.h itself tries less and less often
  told = onItsWay;
  everTold = true;
  if (askedEarly) pace.used();
}

void setup() { beginNode(); }
void loop() { runNode(); }
