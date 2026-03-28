#include "stm32f10x.h" // Device header
#include "usart.h"
#include <stdio.h>
#include <string.h>
#include "delay.h"
#include "esp.h"
#include "oled.h"
#include "led.h"
#include "OtherDev.h"
#include "UserData.h"

extern u8 USART_RX_BUF[];


SendStatus nowsend = sendhum;

int contains_substring(const u8 *main_string, const char *substring)
{
	
	if (strstr((const char *)main_string, substring) != NULL)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


void esp_Rst(void)
{
	memset(USART_RX_BUF, 0, sizeof(USART_RX_BUF)); 
	printf("AT+RST\r\n");						  
	while (0 == contains_substring(USART_RX_BUF, "OK\r\n"));										   
	memset(USART_RX_BUF, 0, sizeof(USART_RX_BUF)); 
}


int esp_Cmd(const char *str, const char *res)
{
	while (0 == contains_substring(USART_RX_BUF, res)) 
	{
		memset(USART_RX_BUF, 0, sizeof(USART_RX_BUF)); 
		printf("%s\r\n", str);						   
		delay_ms(8000);
		delay_ms(8000); 
	}
	memset(USART_RX_BUF, 0, sizeof(USART_RX_BUF)); 

	return 0;
}


char esp_Init(void)
{
	
	esp_Rst();

	esp_Cmd("AT+CWMODE=1", "OK");
	
	esp_Cmd("AT+CWDHCP=1,1", "OK");
	
	esp_Cmd("AT+CWJAP=\"hm\",\"66668888\"", "OK");
	
	esp_Cmd("AT+MQTTUSERCFG=0,1,\"test\",\"5Vqn1Znhcr\",\"version=2018-10-31&res=products%2F5Vqn1Znhcr%2Fdevices%2Ftest&et=1894277545&method=md5&sign=RAchrOZx9KzJ7JX2BdTafA%3D%3D\",0,0,\"\"", "OK");
																												
	esp_Cmd("AT+MQTTCONN=0,\"mqtts.heclouds.com\",1883,1", "OK");
	
	esp_Cmd("AT+MQTTSUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post/reply\",1", "OK");

	esp_Cmd("AT+MQTTSUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/set\",1", "OK");
	
	return 0;
}

int esp_Get(const char *res1, const char *res2)
{
	if (1 == contains_substring(USART_RX_BUF, res1))
	{
		if (1 == contains_substring(USART_RX_BUF, res2))
		{
			return 1; 
		}
	}
	return 0; 
}


int GetOnenetData(void)
{
	if (1 == esp_Get("switch1","true"))
	{
		Relay_ON();
		printf(Send_True);
	}
	else if (1 == esp_Get("switch1","false"))
	{
		Relay_OFF();
		printf(Send_False);
	}
	memset(USART_RX_BUF, 0, sizeof(USART_RX_BUF)); 
	return 0;
}

void SendData(void)
{
	switch(nowsend)
	{
		case sendhum: printf(Send_Onenet_Hum,sensorData.hum );
										nowsend=sendtemp; 
										break;
		case sendtemp: printf(Send_Onenet_Temp, sensorData.temp );
										nowsend=sendtr; 
										
										break;
		case sendtr: printf(Send_Onenet_TU,sensorData.tr);
										nowsend=sendair;
										
										break;
		case sendair:printf(Send_Onenet_MQ135,sensorData.air);	
									nowsend=sendlight;
									
										break;
		case sendlight:printf(Send_Onenet_Light,sensorData.lux);	
									nowsend=sendhum;
									
										break;
	}
}
