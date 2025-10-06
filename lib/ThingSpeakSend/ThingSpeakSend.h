#pragma once
#include <Arduino.h>

bool sendToThingSpeak(float temperature, float humidity, float tempDS18B20, float lightLevel, float duty);
