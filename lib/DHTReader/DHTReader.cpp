#include "DHTReader.h"
#include "config.h"
#include <DHT.h>

static DHT dht(DHT_PIN, DHT_TYPE);
static float temperature = NAN;
static float humidity = NAN;

void setupDHT() {
  dht.begin();
  Serial.println("DHT22 inicializálva.");
}

void readDHT() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("Hiba: nem sikerült a DHT22 olvasás.");
    return;
  }

  temperature = t;
  humidity = h;
  Serial.printf("DHT22: %.1f°C, %.1f%%\n", temperature, humidity);
}

float getTemperature() { return temperature; }
float getHumidity() { return humidity; }
