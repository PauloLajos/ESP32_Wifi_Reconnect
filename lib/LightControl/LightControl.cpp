#include "LightControl.h"
#include "config.h"

static float lightControl = NAN;

void setupLightControl() {
  Serial.println("LightControl inicializálva.");
}

void readLightControl() {
  float t = 33.3;

  if (isnan(t)) {
    Serial.println("Hiba: nem sikerült a LightControl olvasás.");
    return;
  }

  lightControl = t;
  Serial.printf("LightControl: %.1f\n", lightControl);
}

float getLightControl() { return lightControl; }
