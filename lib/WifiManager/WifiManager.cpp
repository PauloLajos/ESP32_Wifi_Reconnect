#include <WiFi.h>
#include "WifiManager.h"
#include "secrets.h"
#include "esp_log.h"

static const char* TAG = "WIFI";

void ConnectedToAP_Handler(WiFiEvent_t wifi_event, WiFiEventInfo_t wifi_info) {
  ESP_LOGI(TAG, "Connected To The WiFi Network");
}

void GotIP_Handler(WiFiEvent_t wifi_event, WiFiEventInfo_t wifi_info) {
  ESP_LOGI(TAG, "Local ESP32 IP: %s", WiFi.localIP().toString().c_str());
}

void WiFi_Disconnected_Handler(WiFiEvent_t wifi_event, WiFiEventInfo_t wifi_info) {
  ESP_LOGW(TAG, "Disconnected From WiFi Network");
  // Attempt Re-Connection
  WiFi.reconnect();
}

void setupWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.onEvent(ConnectedToAP_Handler, ARDUINO_EVENT_WIFI_STA_CONNECTED);
  WiFi.onEvent(GotIP_Handler, ARDUINO_EVENT_WIFI_STA_GOT_IP);
  WiFi.onEvent(WiFi_Disconnected_Handler, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    int retries = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        ESP_LOGI(TAG, "waiting for WiFi... (%d)", ++retries);
        if (++retries > 40) {
            ESP_LOGW(TAG, "\nSikertelen csatlakozás!");
            return;
        }
    }
}
