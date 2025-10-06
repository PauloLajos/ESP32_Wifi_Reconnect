#include "DS18Reader.h"
#include "config.h"
#include "esp_log.h"

static const char* TAG = "DS18";

static float tempDS18 = NAN;

void setupDS18() {
  ESP_LOGI(TAG, "DS18 inicializálva.");
}

void readDS18() {
  float t = 22.2;

  if (isnan(t)) {
    ESP_LOGW(TAG, "Hiba: nem sikerült a DS18 olvasás.");
    return;
  }

  tempDS18 = t;
  ESP_LOGI(TAG, "DS18: %.1f°C\n", tempDS18);
}

float getTempDS18() { return tempDS18; }
