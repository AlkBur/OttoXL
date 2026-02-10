#include "wifi_mgr.h"
#include "config.h"
#include <WiFi.h>

static bool apMode = false;

void wifiInit()
{
	WiFi.mode(WIFI_STA);
	WiFi.begin(STA_SSID, STA_PASS);

	unsigned long start = millis();
	while (WiFi.status() != WL_CONNECTED &&
		   millis() - start < WIFI_TIMEOUT)
	{
		delay(300);
	}

	if (WiFi.status() != WL_CONNECTED)
	{
		WiFi.mode(WIFI_AP);
		WiFi.softAP(AP_SSID, AP_PASS);
		apMode = true;
	}
}

bool wifiIsAP()
{
	return apMode;
}