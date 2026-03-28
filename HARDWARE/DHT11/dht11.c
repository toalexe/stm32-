#include "dht11.h"
#include "delay.h"
#include "UserData.h"
#include "oled.h"

//将端口初始化为输入模式
void dht11_gpio_input(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(DHT11_RCC, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;
   GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; 
    
    GPIO_Init(DHT11_GPIO_TYPE, &GPIO_InitStructure);
}
//将端口初始化为输出模式
void dht11_gpio_output(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    RCC_APB2PeriphClockCmd(DHT11_RCC, ENABLE);
    
    GPIO_InitStructure.GPIO_Pin = DHT11_GPIO_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 

    GPIO_Init(DHT11_GPIO_TYPE, &GPIO_InitStructure);
}
//重置
void dht11_reset(void)
{
    dht11_gpio_output();
    DHT11_OUT_L;
	//至少拉低20ms
    delay_ms(20);
    DHT11_OUT_H;
	//主机拉高20~40us
    delay_us(30);
    dht11_gpio_input();
}
//读取数据
u16 dht11_scan(void)
{
    return DHT11_IN;
}
//读取一bit数据
u16 dht11_read_bit(void)
{
    while (DHT11_IN == RESET);
    delay_us(40);
    if (DHT11_IN == SET)
    {
        while (DHT11_IN == SET);
        return 1;
    }
    else
    {
        return 0;
    }
}
//读取一字节数据
u16 dht11_read_byte(void)
{
    u16 i;
    u16 data = 0;
    for (i = 0; i < 8; i++)
    {
        data <<= 1;
        data |= dht11_read_bit();
    }
    return data;
}
//读取所有数据 共5字节: byte0 		byte1 		byte2 		byte3 		byte 4
//										湿度整数 	湿度小数 	温度整数 	温度小数 	校验码
u16 dht11_read_data(u8 buffer[5])
{
    u16 i = 0;
    u8 checksum;
    dht11_reset();
    if (dht11_scan() == RESET)
    {
        while (dht11_scan() == RESET);
        while (dht11_scan() == SET);
        for (i = 0; i < 5; i++)
        {
            buffer[i] = dht11_read_byte();
        }
        while (dht11_scan() == RESET);
        dht11_gpio_output();
        DHT11_OUT_H;
        
        checksum = buffer[0] + buffer[1] + buffer[2] + buffer[3];
        if (checksum != buffer[4])
        {
            return 1;
        }
    }
    return 0;
}


void Dht11_Data(void){
	u8 buffer[5];
	if (dht11_read_data(buffer) == 0) 
		{
			sensorData.hum = buffer[0] + buffer[1] / 10;  
			sensorData.temp = buffer[2] + buffer[3] / 10; 
		}
		OLED_ShowNum(2, 7, sensorData.temp, 2); 
		OLED_ShowNum(2, 13, sensorData.hum, 2 );  
}

