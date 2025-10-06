#include "LightControl.h"
#include "config.h"
#include "esp_log.h"

static const char* TAG = "LIGHT";

static float lightControl = NAN;

void setupLightControl() {
  ESP_LOGI(TAG, "LightControl inicializálva.");
}

void readLightControl() {
  float t = 33.3;

  if (isnan(t)) {
    ESP_LOGW(TAG, "Hiba: nem sikerült a LightControl olvasás.");
    return;
  }

  lightControl = t;
  ESP_LOGI(TAG, "LightControl: %.1f\n", lightControl);
}

float getLightControl() { return lightControl; }
