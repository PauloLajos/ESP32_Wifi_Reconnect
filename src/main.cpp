#include <Arduino.h>
#include "Tasks.h"

void setup() {
  Serial.begin(115200);
  delay(1000); // Várakozás a Serial indulására

  setupTasks();
}

void loop() {
  runTasks();
}
