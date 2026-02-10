#pragma once
#include <Arduino.h>

typedef struct
{
	uint8_t servo[4];
	uint8_t screen;
	uint8_t track;
	uint8_t volume;
	uint32_t timestamp;
} ControlPacket;

extern QueueHandle_t controlQueue;
extern volatile bool otaInProgress;

void controlInit();
void controlTask(void *);