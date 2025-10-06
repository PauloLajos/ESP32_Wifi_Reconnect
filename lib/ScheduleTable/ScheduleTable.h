#pragma once
#include <Arduino.h>

extern const uint8_t scheduleTable[24][4];
void getTargetForCurrentHour(float outLevels[4]);
