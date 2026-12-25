// A tool for trying the magnetic sensor and for finding a good place for it. Load it on the same
// unit, keep the USB cable in, and open the Serial Monitor at 115200 baud. It learns the field for
// five seconds and then prints, twice a second, how far the field is from that, in milligauss.
// Press Enter to learn again. Load vehicle_sensor afterwards.
#include <Adafruit_TinyUSB.h>

#include "mmc5983.h"

Mmc5983 magnet(D6, D7);  // SCL, SDA
Field empty;

void learn() {
  Serial.println("Learning. Keep still...");
  Field sum = {0, 0, 0}, now;
  int good = 0;
  for (int i = 0; i < 50; i++) {
    if (magnet.read(now)) {
      sum = {sum.x + now.x, sum.y + now.y, sum.z + now.z};
      good++;
    }
    delay(90);
  }
  if (good) empty = {sum.x / good, sum.y / good, sum.z / good};
  Serial.printf("Field %.0f mG. The Earth's own is about 250 to 650.\n", strength(empty));
}

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(50);
  while (!magnet.begin()) {
    Serial.println("The magnetic sensor does not answer. Check its four wires.");
    delay(2000);
  }
  learn();
}

void loop() {
  if (Serial.available()) {
    while (Serial.available()) Serial.read();
    magnet.centre();
    learn();
  }
  Field now;
  if (magnet.read(now)) {
    const float change = apart(now, empty);
    Serial.printf("%6.1f mG ", change);
    for (int i = 0; i < change / 2 && i < 60; i++) Serial.print('#');
    Serial.println();
  } else {
    Serial.println("No answer from the sensor");
  }
  delay(500);
}
