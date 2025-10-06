#include "DHTReader.h"
#include "config.h"
#include <DHT.h>
#include "esp_log.h"

static const char* TAG = "DHT";

static DHT dht(DHT_PIN, DHT_TYPE);
static float temperature = NAN;
static float humidity = NAN;

void setupDHT() {
  dht.begin();
  ESP_LOGI(TAG, "DHT22 inicializálva.");
}

void readDHT() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    ESP_LOGW(TAG, "Hiba: nem sikerült a DHT22 olvasás.");
    return;
  }

  temperature = t;
  humidity = h;
  ESP_LOGI(TAG, "DHT22: %.1f°C, %.1f%%\n", temperature, humidity);
}

float getTemperature() { return temperature; }
float getHumidity() { return humidity; }
