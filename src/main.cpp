#include "config.h"
#include "wifi_mgr.h"
#include "ota_mgr.h"
#include "espnow_mgr.h"
#include "web_mgr.h"
#include "ws_mgr.h"
#include "control.h"

void setup()
{
  Serial.begin(115200);

  wifiInit();
  otaInit();
  espNowInit();
  webInit();
  wsInit();
  controlInit();

  xTaskCreate(webTask, "WEB", 4096, NULL, 1, NULL);
  xTaskCreate(wsTask, "WS", 4096, NULL, 2, NULL);
  xTaskCreate(otaTask, "OTA", 4096, NULL, 4, NULL);
  xTaskCreate(controlTask, "CTL", 4096, NULL, 3, NULL);
}

void loop()
{
  vTaskDelay(portMAX_DELAY);
}