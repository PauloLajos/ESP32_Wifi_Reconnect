#include <TaskScheduler.h>
#include <WiFi.h>
#include "Tasks.h"
#include "DHTReader.h"
#include "ThingSpeakSend.h"
//#include "FlashLed.h"
#include "config.h"
#include "WifiManager.h"
#include "LDRSensor.h"
#include "DS18Reader.h"
#include "LightControl.h"
#include "PwmControl.h"
#include "ScheduleTable.h"
#include "esp_log.h"

static const char* TAG = "TASKS";



Scheduler runner;

// NTP időszinkron állapot
bool timeSynced = false;
int ntpAttempt = 0;

// Feladatok
void syncTimeStart_cb();
void checkTimeSync_cb();

// Egyszer lefutó task az induláshoz
Task taskSyncTimeStart(0, TASK_ONCE, &syncTimeStart_cb);
// Ismétlődő task, ami ellenőrzi, mikor lesz sikeres a szinkron
Task taskCheckTimeSync(500, TASK_FOREVER, &checkTimeSync_cb);
// Újraszinkron 24 óránként
Task taskResyncTime(24UL * 60UL * 60UL * 1000UL, TASK_FOREVER, &syncTimeStart_cb, &runner);

static float newTargets[CHANNELS];
static int lastHour = -1;

static float lastTemp = NAN;
static float lastHum = NAN;
static float lastTempDS18B20 = NAN;
static float lastLightLevel = NAN;
static float lastDuty = NAN;

// ---- Időzített feladatok ----
void taskUpdatePWM_cb();
void taskCheckHour_cb();
void taskReadDHT_cb();
void taskReadDS18_cb();
void taskReadLightControl_cb();
void taskReadLDR_cb();
void taskSendThingSpeak_cb();

Task taskUpdatePWM(PWM_UPDATE_INTERVAL, TASK_FOREVER, &taskUpdatePWM_cb, &runner);
Task taskCheckHour(PWM_TASK_CHECK_INTERVAL, TASK_FOREVER, &taskCheckHour_cb, &runner);
Task taskReadDHT(DHT_INTERVAL, TASK_FOREVER, &taskReadDHT_cb, &runner);
Task taskReadDS18(DS18_INTERVAL, TASK_FOREVER, &taskReadDS18_cb, &runner);
Task taskReadLightControl(LightControl_INTERVAL, TASK_FOREVER, &taskReadLightControl_cb, &runner);
Task taskReadLDR(LDR_INTERVAL, TASK_FOREVER, &taskReadLDR_cb, &runner);
Task taskSendThingSpeak(THINGSPEAK_INTERVAL, TASK_FOREVER, &taskSendThingSpeak_cb, &runner);



// ---- Setup -------------------------------------------------------------
void setupTasks() {
  ESP_LOGI(TAG, "\n--- Rendszer inicializálás ---");

  ESP_LOGI(TAG, "WiFi csatlakozás...");
  setupWifi();

  ESP_LOGI(TAG, "DHT22 szenzor inicializálása...");
  setupDHT();

  ESP_LOGI(TAG, "DS18B20 szenzor inicializálása...");
  setupDS18();

  ESP_LOGI(TAG, "Fényvezérlés inicializálása...");
  setupLightControl();

  ESP_LOGI(TAG, "LDR szenzor inicializálása...");
  ldr_init();

  ESP_LOGI(TAG, "LED inicializálása...");
  //setupFlashLed();

  //runner.init();

  runner.addTask(taskSyncTimeStart);
  runner.addTask(taskCheckTimeSync);
  runner.addTask(taskResyncTime);  
  runner.addTask(taskReadDHT);
  runner.addTask(taskReadDS18);
  runner.addTask(taskReadLightControl);
  runner.addTask(taskReadLDR);
  runner.addTask(taskSendThingSpeak);
  runner.addTask(taskUpdatePWM);
  runner.addTask(taskCheckHour);

  // ---- Feladatok aktiválása ----
  taskSyncTimeStart.enable();
  taskResyncTime.enable();
  taskReadDHT.enable();
  taskReadDS18.enable();
  taskReadLightControl.enable();
  taskReadLDR.enable();
  taskSendThingSpeak.enable();
  taskUpdatePWM.enable();
  taskCheckHour.enable();

  //flashLed(3, LED_BLINK_FAST); // gyors villogás induláskor
  ESP_LOGI(TAG, "Feladatok engedélyezve!");
}

// ---- Fő ciklus -------------------------------------------------------------
void runTasks() {
  runner.execute();
}

// ---- Callbackek -------------------------------------------------------------

void syncTimeStart_cb() {
  ESP_LOGI(TAG, "NTP szinkronizálás indítása...");
  configTzTime(TIMEZONE, NTP_SERVER, NTP_SERVER2);

  ntpAttempt = 0;
  timeSynced = false;

  taskCheckTimeSync.enable();
}

void checkTimeSync_cb() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    timeSynced = true;
    ESP_LOGI(TAG, "⏰ Idő sikeresen szinkronizálva!");
    ESP_LOGI(TAG, "Aktuális helyi idő: %02d:%02d\n", timeinfo.tm_hour, timeinfo.tm_min);

    taskCheckTimeSync.disable();
  } else {
    ntpAttempt++;
    if (ntpAttempt % 10 == 0) {
      ESP_LOGW(TAG, "Még nincs idő (%d próbálkozás)...\n", ntpAttempt);
    }
  }
}

void taskUpdatePWM_cb() {
  updatePWMGradually();
}

void taskCheckHour_cb() {
  if (!timeSynced) return;

  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    int hour = timeinfo.tm_hour;
    if (hour != lastHour) {
      getTargetForCurrentHour(newTargets);
      setTargetLevels(newTargets);
      lastHour = hour;
      ESP_LOGI(TAG, "Új célértékek beállítva a %d. órára: %.0f, %.0f, %.0f, %.0f\n",
        hour, newTargets[0], newTargets[1], newTargets[2], newTargets[3]);
    }
  } else {
    ESP_LOGW(TAG, "NTP idő nem elérhető, óra ellenőrzés kihagyva.");
    timeSynced = false;
  }
}

void taskReadDHT_cb() {
  readDHT();
  lastTemp = getTemperature();
  lastHum = getHumidity();
}

void taskReadDS18_cb() {
  readDS18();
  lastTempDS18B20 = getTempDS18();
}

void taskReadLightControl_cb() {
  readLightControl();
  lastLightLevel = getLightControl();
}

void taskReadLDR_cb() {
  ldr_read_normalized();
  lastDuty = ldr_get_lightLevel();
}

void taskSendThingSpeak_cb() {
  bool allValid =
    !isnan(lastTemp) &&
    !isnan(lastHum) &&
    !isnan(lastTempDS18B20) &&
    !isnan(lastLightLevel) &&
    !isnan(lastDuty);

  if (allValid) {
    sendToThingSpeak(lastTemp, lastHum, lastTempDS18B20, lastLightLevel, lastDuty);
    ESP_LOGI(TAG, "✅ Adatok elküldve a ThingSpeak-re.");
    //flashLed(2, LED_BLINK_SLOW);
  } else {
    ESP_LOGW(TAG, "⚠️  Nem minden adat érvényes, kihagyva a küldést.");
    //flashLed(5, LED_BLINK_FAST);
  }
}
