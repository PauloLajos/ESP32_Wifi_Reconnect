#include "ScheduleTable.h"

// 24 óra × 4 csatorna, 0–5 fokozat
// Példa: reggel fokozatosan növekvő, este csökkenő fény
const uint8_t scheduleTable[24][4] = {
  {0,0,0,0}, {0,0,0,0}, {1,1,1,0}, {2,2,2,1}, {3,3,3,1}, {4,4,4,2},
  {5,5,5,3}, {5,5,5,4}, {5,5,5,5}, {4,4,4,5}, {3,3,3,4}, {2,2,2,3},
  {1,1,1,2}, {0,0,0,1}, {0,0,0,0}, {0,0,0,0},
  {1,1,1,0}, {2,2,2,1}, {3,3,3,1}, {4,4,4,2},
  {5,5,5,3}, {3,3,3,2}, {1,1,1,1}, {0,0,0,0}
};

void getTargetForCurrentHour(float outLevels[4]) {
  int hour = (millis() / 3600000UL) % 24; // egyszerű teszteléshez
  for (int i = 0; i < 4; i++) {
    outLevels[i] = map(scheduleTable[hour][i], 0, 5, 0, 1023);
  }
}
