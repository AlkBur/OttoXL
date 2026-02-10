#include "web_mgr.h"
#include <WebServer.h>

WebServer server(80);

static const char PAGE[] PROGMEM = "<h1>ESP32 Control</h1>";

void webInit()
{
	server.on("/", []()
			  { server.send_P(200, "text/html", PAGE); });
	server.begin();
}

void webTask(void *)
{
	while (true)
	{
		server.handleClient();
		vTaskDelay(pdMS_TO_TICKS(5));
	}
}