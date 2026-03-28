#ifndef __LED_H
#define __LED_H	 
#include "sys.h"
#include "delay.h"
void LEDBEEP_Init(void);

void BlueLed_ON(void);
void RedLed_ON(void);
void BlueLed_OFF(void);
void RedLed_OFF(void);
void Decision_Td(void);

#endif
