#ifndef __UD_H
#define __UD_H
#include <sys.h>

typedef struct Data
{
	u8 hum;
	u8 temp;
	u8 lux;
	u8 tr;
	u8 air;
}Data;

extern Data sensorData;

typedef enum{
	sendhum=0,
	sendtemp,
	sendtr,
	sendair,
	sendlight
}SendStatus;

#endif

