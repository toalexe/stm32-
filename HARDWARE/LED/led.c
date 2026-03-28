#include "led.h"
#include "timer.h"
#include "Servo.h"
#include "UserData.h"
void LEDBEEP_Init(void)
{ 
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB, ENABLE);	 
    GPIO_InitStructure.GPIO_Pin =GPIO_Pin_9|GPIO_Pin_10;				
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
		GPIO_InitStructure.GPIO_Pin =GPIO_Pin_12;				
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 
    GPIO_Init(GPIOB, &GPIO_InitStructure);
		PAout(9)=1;
		PAout(10)=1;
		PBout(12)=1;
}


void MQ135_Waring(void){
	PBout(12)=0;
	Time2_delay();
	PBout(12)=1;
	Time2_delay();
}

void Decision_Td(void){
	if(sensorData.lux<=60){
		PAout(9)=0;
		LightSwitch(1);
	}else {LightSwitch(2);PAout(9)=1;}
	if(sensorData.hum<75){
		PAout(10)=0;
	}else {PAout(10)=1;}
	if(sensorData.air>15){
		MQ135_Waring();
	}
}
