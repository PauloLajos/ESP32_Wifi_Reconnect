#include "LDRSensor.h"
#include "config.h"
#include "esp_log.h"

static const char* TAG = "LDR";

static float lightLevel = NAN;

void ldr_init() {
  pinMode(LDR_PIN, INPUT);
}

void ldr_read_normalized() {
  float raw = analogRead(LDR_PIN);
  float d = constrain(raw / 4095.0f * 100.0f, 0.0f, 100.0f);  // 0-100% közé
  lightLevel = roundf(d * 10) / 10.0f;                              // 1 tizedesre kerekítés
  ESP_LOGI(TAG, "LDR: %.1f\n", lightLevel);
}

float ldr_get_lightLevel() {
  return lightLevel;
}
