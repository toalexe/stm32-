#include "OtherDev.h"
#include "oled.h"
#include "led.h"

void Relay_Init(void)
{ 
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	 
    GPIO_InitStructure.GPIO_Pin =GPIO_Pin_7;				
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}


void Relay_ON(void){
	PBout(7)=0;
}

void Relay_OFF(void){
	PBout(7)=1;
}
