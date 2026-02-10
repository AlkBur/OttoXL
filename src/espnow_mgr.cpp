#include "espnow_mgr.h"
#include "control.h"
#include <esp_now.h>
#include <WiFi.h>

static void onRecv(const uint8_t *, const uint8_t *data, int len)
{
	if (len != sizeof(ControlPacket))
		return;
	ControlPacket pkt;
	memcpy(&pkt, data, sizeof(pkt));
	pkt.timestamp = millis();
	xQueueOverwriteFromISR(controlQueue, &pkt, NULL);
}

void espNowInit()
{
	esp_now_init();
	esp_now_register_recv_cb(onRecv);
}