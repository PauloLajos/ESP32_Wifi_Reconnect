#include <Arduino.h>
#include "Scheduler.h"

void setup() {
  Serial.begin(115200);
  delay(1000); // Várakozás a Serial indulására

  setupScheduler();
}

void loop() {
  runScheduler();
}
