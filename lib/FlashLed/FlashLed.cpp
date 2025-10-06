#include "FlashLed.h"
#include "config.h"
#include <TaskScheduler.h>

extern Scheduler runner;  // fő ütemező a Scheduler.cpp-ből

// Belső állapot
static int flashCount = 0;
static int flashDelay = 0;
static int flashRemaining = 0;
static bool ledState = false;

// Task callback
void taskFlashCallback();

// Task példány – csak ha szükség van rá
Task taskFlash(0, TASK_FOREVER, &taskFlashCallback, &runner, false);

void setupFlashLed() {
  pinMode(LED_BLINK_PIN, OUTPUT);
  digitalWrite(LED_BLINK_PIN, LOW);
}

// Villogás indítása (nem blokkoló)
void flashLed(int times, int delayMs) {
  flashCount = times;
  flashDelay = delayMs;
  flashRemaining = times * 2;  // HIGH + LOW ciklusok
  ledState = false;
  taskFlash.setInterval(flashDelay);
  taskFlash.enableIfNot();
}

// Task hívásánál fut le minden "villanás"
void taskFlashCallback() {
  if (flashRemaining > 0) {
    ledState = !ledState;
    digitalWrite(LED_BLINK_PIN, ledState ? HIGH : LOW);
    flashRemaining--;
  } else {
    digitalWrite(LED_BLINK_PIN, LOW);
    taskFlash.disable(); // kész a villogás
  }
}
