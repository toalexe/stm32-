#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "esp.h"
#include "dht11.h"
#include "ADC.h"
#include "oled.h"
#include "timer.h"
#include "Servo.h"
#include "OtherDev.h"
#include "UserData.h"


unsigned int time;
Data sensorData={0};

int main(void)
{        
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); 
	OLED_Init();
	OLED_Clear();
	OLED_ShowString(2,5,"Loading...");
	TIM2_Init();
	TIM3_Init();
	ADC1_Init();
	uart_init(115200);     
	delay_init();         
	LEDBEEP_Init();
	SG90_Init();
	esp_Init();
	Show_Info();
	
	while(1)
  {
		GetOnenetData();
		Dht11_Data();
		Get_LDRdata();
		Get_Adc_TR();
		MQ135_GetData_PPM();
		Decision_Td();
		if(++time>=10)
		{
			SendData();
			time=0;
		}
	}
}   
