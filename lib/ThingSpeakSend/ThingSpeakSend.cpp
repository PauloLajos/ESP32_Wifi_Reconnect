#include <ThingSpeak.h>
#include "ThingSpeakSend.h"
#include "config.h"
#include "secrets.h"  // WiFi és ThingSpeak kulcsok
#include <WiFi.h>
#include "esp_log.h"

static const char* TAG = "THINGSPEAK";

WiFiClient client;

bool sendToThingSpeak(float temperature, float humidity, float tempDS18B20, float lightLevel, float duty) {
  ThingSpeak.begin(client);

  ThingSpeak.setField(1, temperature);
  ThingSpeak.setField(2, humidity);
  ThingSpeak.setField(3, tempDS18B20);
  ThingSpeak.setField(4, lightLevel);
  ThingSpeak.setField(5, duty);

  int result = ThingSpeak.writeFields(THINGSPEAK_CHANNEL_ID, THINGSPEAK_API_KEY);
  if (result == 200) {
    ESP_LOGI(TAG, "✅ Adatok sikeresen elküldve.");
    return true;
  } else {
    ESP_LOGW(TAG, "❌ Küldési hiba, kód: %d\n", result);
    return false;
  }
}
