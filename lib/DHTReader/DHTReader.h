#pragma once
#include <Arduino.h>

void setupDHT();
void readDHT();
float getTemperature();
float getHumidity();
