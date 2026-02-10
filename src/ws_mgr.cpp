#include "ws_mgr.h"
#include "control.h"
#include <WebSocketsServer.h>

WebSocketsServer ws(81);

void wsEvent(uint8_t, WStype_t t, uint8_t *p, size_t)
{
	if (t != WStype_TEXT)
		return;

	ControlPacket pkt{};
	pkt.servo[0] = atoi((char *)p);
	xQueueOverwrite(controlQueue, &pkt);
}

void wsInit()
{
	ws.begin();
	ws.onEvent(wsEvent);
}

void wsTask(void *)
{
	while (true)
	{
		ws.loop();
		vTaskDelay(pdMS_TO_TICKS(5));
	}
}