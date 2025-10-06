#pragma once

// ====== PWM beállítások ====================================================

// PWM frissítési időköz (ms)
#define PWM_UPDATE_INTERVAL 1000  // 1000 ms = 1 másodperc
#define PWM_TASK_CHECK_INTERVAL 60000 // 60000 ms = 1 perc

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
#define DHT_INTERVAL 20*1000  // 1000 ms = 1 másodperc

// DS18B20 szenzorhoz
#define DS18_PIN 17
#define DS18_INTERVAL 20*1000  // 1000 ms = 1 másodperc

// LightControl szenzorhoz
#define LightControl_INTERVAL 20*1000  // 1000 ms = 1 másodperc

// LDR szenzorhoz
#define LDR_PIN 34
#define LDR_INTERVAL 20*1000  // 1000 ms = 1 másodperc

// ThingSpeak küldési időköz
#define THINGSPEAK_INTERVAL 60*1000  // 1000 ms = 1 másodperc

// ====== NTP beállítások ====================================================

// NTP szerver címe
#define NTP_SERVER "pool.ntp.org"
#define NTP_SERVER2 "time.nist.gov"
// Időzóna beállítás (CET/CEST)
#define TIMEZONE "CET-1CEST,M3.5.0/2,M10.5.0/3"
