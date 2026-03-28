#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"
void TIM3_Init(void);
void ADC1_Init(void);
uint16_t Get_ADC(uint8_t ADC_Channel);
void  Get_LDRdata(void);
void 	Get_Adc_TR(void);
void  MQ135_GetData_PPM(void);
void Check(void);
#endif
