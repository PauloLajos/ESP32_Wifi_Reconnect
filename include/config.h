#pragma once

#define LED_BLINK_PIN 5
// Villogási sebességek (ms)
#define LED_BLINK_SLOW 1000   // lassú villogás (WiFi csatlakozva)
#define LED_BLINK_FAST 200    // gyors villogás (WiFi nincs)

// DHT szenzorhoz
#define DHT_PIN 22
#define DHT_TYPE DHT22
#define DHT_INTERVAL 5*1000  // 1000 ms = 1 másodperc

// DS18B20 szenzorhoz
#define DS18_PIN 21
#define DS18_INTERVAL 10*1000  // 1000 ms = 1 másodperc

// LightControl szenzorhoz
#define LightControl_INTERVAL 10*1000  // 1000 ms = 1 másodperc

// LDR szenzorhoz
#define LDR_PIN 34
#define LDR_INTERVAL 10*1000  // 1000 ms = 1 másodperc

// ThingSpeak küldési időköz
#define THINGSPEAK_INTERVAL 60*1000  // 1000 ms = 1 másodperc

// ====== NTP beállítások ======
// NTP szerver címe
#define NTP_SERVER "pool.ntp.org"
// Időzóna eltolás (másodpercben): pl. CET = 3600
#define GMT_OFFSET_SEC 3600
// Nyári idő (másodpercben): CEST = 3600, ha nincs -> 0
#define DAYLIGHT_OFFSET_SEC 3600

