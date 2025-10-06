#pragma once

// ====== PWM beállítások ====================================================

// PWM csatornák száma
#define CHANNELS 4

// PWM lábak tömbje
#define PWM_PIN_1 18
#define PWM_PIN_2 19
#define PWM_PIN_3 21
#define PWM_PIN_4 22

// PWM frekvencia (Hz)
#define PWM_FREQ 5000

// Felbontás (bit) — 8, 10, 12, vagy akár 16 lehet
#define PWM_RESOLUTION 10

// Csatornák hozzárendelése
#define PWM_CH0 0
#define PWM_CH1 1
#define PWM_CH2 2
#define PWM_CH3 3

// Maximális duty (a felbontás alapján)
#define PWM_DUTY_MAX ((1 << PWM_RESOLUTION) - 1)
// Fényerő módosítás sebessége vagy gamma korrekcióhoz tartozó paraméterek ide jöhetnek
#define GAMMA_CORRECTION true
#define GAMMA_VALUE 2.2
#define STEP_SIZE 1.0  // egyszerre 1 egységgel közelítünk


// ====== Általános beállítások ====================================================

// LED villogtatáshoz
#define LED_BLINK_PIN 5
// Villogási sebességek (ms)
#define LED_BLINK_SLOW 1000   // lassú villogás (WiFi csatlakozva)
#define LED_BLINK_FAST 200    // gyors villogás (WiFi nincs)

// DHT szenzorhoz
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define DHT_INTERVAL 5*1000  // 1000 ms = 1 másodperc

// DS18B20 szenzorhoz
#define DS18_PIN 17
#define DS18_INTERVAL 10*1000  // 1000 ms = 1 másodperc

// LightControl szenzorhoz
#define LightControl_INTERVAL 10*1000  // 1000 ms = 1 másodperc

// LDR szenzorhoz
#define LDR_PIN 34
#define LDR_INTERVAL 10*1000  // 1000 ms = 1 másodperc

// ThingSpeak küldési időköz
#define THINGSPEAK_INTERVAL 60*1000  // 1000 ms = 1 másodperc

// ====== NTP beállítások ====================================================

// NTP szerver címe
#define NTP_SERVER "pool.ntp.org"
// Időzóna eltolás (másodpercben): pl. CET = 3600
#define GMT_OFFSET_SEC 3600
// Nyári idő (másodpercben): CEST = 3600, ha nincs -> 0
#define DAYLIGHT_OFFSET_SEC 3600

