#include "ota_mgr.h"
#include "control.h"
#include <ArduinoOTA.h>

void otaInit()
{
	ArduinoOTA
		.onStart([]()
				 { otaInProgress = true; })
		.onEnd([]()
			   { ESP.restart(); });

	ArduinoOTA.setHostname("esp32-c3");
	ArduinoOTA.begin();
}

void otaTask(void *)
{
	while (true)
	{
		ArduinoOTA.handle();
		vTaskDelay(pdMS_TO_TICKS(10));
	}
}