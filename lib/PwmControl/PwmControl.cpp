#include "PwmControl.h"
#include "config.h"
#include "esp_log.h"

static const char* TAG = "PWM";

const uint8_t pwmPins[CHANNELS] = {
  PWM_PIN_1,
  PWM_PIN_2,
  PWM_PIN_3,
  PWM_PIN_4
};
float currentLevels[CHANNELS] = { 0, 0, 0, 0 };
float targetLevels[CHANNELS]  = { 0, 0, 0, 0 };

void setupPWM() {
  for (int i = 0; i < CHANNELS; i++) {
    ledcSetup(i, PWM_FREQ, PWM_RESOLUTION);
    ledcAttachPin(pwmPins[i], i);
    ledcWrite(i, 0);
  }
}

void setTargetLevels(float newLevels[CHANNELS]) {
  for (int i = 0; i < CHANNELS; i++) { 
    targetLevels[i] = constrain(newLevels[i], 0, 1023);
  }
}

void updatePWMGradually() {
  for (int i = 0; i < CHANNELS; i++) {
    if (fabs(targetLevels[i] - currentLevels[i]) >= STEP_SIZE) {
      if (targetLevels[i] > currentLevels[i]) currentLevels[i] += STEP_SIZE;
      else currentLevels[i] -= STEP_SIZE;
      ledcWrite(i, (int)currentLevels[i]);
      ESP_LOGI(TAG, "Channel %d PWM updated to %d\n", i, (int)currentLevels[i]);
    }
  }
}
