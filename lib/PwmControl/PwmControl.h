#pragma once
#include <Arduino.h>
#include "config.h"


void setupPWM();
void setTargetLevels(float newLevels[CHANNELS]);
void updatePWMGradually();
