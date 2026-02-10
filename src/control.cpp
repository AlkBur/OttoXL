#include "control.h"
#include "config.h"
#include <ESP32Servo.h>
#include <DFRobotDFPlayerMini.h>

QueueHandle_t controlQueue;
volatile bool otaInProgress = false;

Servo servos[4];
HardwareSerial dfSerial(1);
DFRobotDFPlayerMini dfplayer;

void controlInit()
{
	for (int i = 0; i < 4; i++)
	{
		servos[i].setPeriodHertz(50); // MG996
		servos[i].attach(SERVO_PINS[i], 500, 2500);
	}

	// 180° сервы
	servos[0].write(90);
	servos[1].write(90);

	// 360° сервы — СТОП
	servos[2].write(90);
	servos[3].write(90);

	dfSerial.begin(9600, SERIAL_8N1, DF_RX, DF_TX);
	dfplayer.begin(dfSerial);
	dfplayer.volume(20);

	controlQueue = xQueueCreate(1, sizeof(ControlPacket));
}

void controlTask(void *)
{
	ControlPacket pkt;

	while (true)
	{
		if (xQueueReceive(controlQueue, &pkt, portMAX_DELAY))
		{
			if (otaInProgress)
				continue;

			// MG996 180°
			servos[0].write(constrain(pkt.servo[0], 0, 180));
			servos[1].write(constrain(pkt.servo[1], 0, 180));

			// MG996 360°
			// 90 = стоп, <90 / >90 — скорость
			servos[2].write(constrain(pkt.servo[2], 0, 180));
			servos[3].write(constrain(pkt.servo[3], 0, 180));

			if (pkt.volume <= 30)
				dfplayer.volume(pkt.volume);

			if (pkt.track)
				dfplayer.play(pkt.track);
		}
	}
}