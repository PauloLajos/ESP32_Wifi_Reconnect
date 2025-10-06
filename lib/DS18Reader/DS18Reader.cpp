#include "DS18Reader.h"
#include "config.h"

static float tempDS18 = NAN;

void setupDS18() {
  Serial.println("DS18 inicializálva.");
}

void readDS18() {
  float t = 22.2;

  if (isnan(t)) {
    Serial.println("Hiba: nem sikerült a DS18 olvasás.");
    return;
  }

  tempDS18 = t;
  Serial.printf("DS18: %.1f°C\n", tempDS18);
}

float getTempDS18() { return tempDS18; }
