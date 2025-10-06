#include <TaskSchedulerDeclarations.h>
#include "Scheduler.h"
#include "DHTReader.h"
#include "ThingSpeakSend.h"
#include "FlashLed.h"
#include "config.h"
#include "WifiManager.h"
#include "LDRSensor.h"
#include "DS18Reader.h"
#include "LightControl.h"



Scheduler runner;

void taskReadDHTCallback();
void taskReadDS18Callback();
void taskReadLightControlCallback();
void taskReadLDRCallback();
void taskSendThingSpeakCallback();

static float lastTemp = NAN;
static float lastHum = NAN;
static float lastTempDS18B20 = NAN;
static float lastLightLevel = NAN;
static float lastDuty = NAN;

Task taskReadDHT(DHT_INTERVAL, TASK_FOREVER, &taskReadDHTCallback, &runner);  // DHT olvasó feladat
Task taskReadDS18(DS18_INTERVAL, TASK_FOREVER, &taskReadDS18Callback, &runner); // DS18 olvasó feladat
Task taskReadLightControl(LightControl_INTERVAL, TASK_FOREVER, &taskReadLightControlCallback, &runner); // LightControl olvasó feladat
Task taskReadLDR(LDR_INTERVAL, TASK_FOREVER, &taskReadLDRCallback, &runner);  // LDR olvasó feladat
Task taskSendThingSpeak(THINGSPEAK_INTERVAL, TASK_FOREVER, &taskSendThingSpeakCallback, &runner); // ThingSpeak küldő feladat

void setupScheduler() {
  Serial.println("Connecting to WiFi...");
  setupWifi();
  Serial.println();

  Serial.println("Setup DHT22 sensor...");
  setupDHT();

  Serial.println("Setup DS18 sensor...");
  setupDS18();

  Serial.println("Setup LightControl...");
  setupLightControl();

  Serial.println("Setup LDR sensor...");
  ldr_init();

  Serial.println("LED setup...");
  setupFlashLed();

  taskReadDHT.enable();
  taskReadDS18.enable();
  taskReadLightControl.enable();
  taskReadLDR.enable();
  taskSendThingSpeak.enable();
  flashLed(3, LED_BLINK_FAST); // Induláskor gyors villogás
}

void runScheduler() {
  runner.execute();
}

void taskReadDHTCallback() {
  readDHT();
  lastTemp = getTemperature();
  lastHum = getHumidity();
}

void taskReadDS18Callback() {
  readDS18();
  lastTempDS18B20 = getTempDS18();
}

void taskReadLightControlCallback() {
  readLightControl();
  lastLightLevel = getLightControl();
}

void taskReadLDRCallback() {
  ldr_read_normalized();
  lastDuty = ldr_get_lightLevel();
}

void taskSendThingSpeakCallback() {
  bool allValid =
    !isnan(lastTemp) &&
    !isnan(lastHum) &&
    !isnan(lastTempDS18B20) &&
    !isnan(lastLightLevel) &&
    !isnan(lastDuty);

  if (allValid) {
    sendToThingSpeak(lastTemp, lastHum, lastTempDS18B20, lastLightLevel, lastDuty);
    Serial.println("Adatok elküldve a ThingSpeak-re.");
    flashLed(2, LED_BLINK_SLOW); // Sikeres küldés esetén lassú villogás
  } else {
    Serial.println("Hiba: Nem minden adat érvényes, nem küldöm el a ThingSpeak-re.");
    flashLed(5, LED_BLINK_FAST); // Hibás adat esetén gyorsabb villogás
  }
}
