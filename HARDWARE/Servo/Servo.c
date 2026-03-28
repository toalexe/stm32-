#include "Servo.h"

void SG90_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStruct;
    TIM_OCInitTypeDef TIM_OCInitStruct;

    // 使能时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);  // TIM4时钟使能
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE); // GPIOB时钟使能
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);  // 复用功能时钟使能

    // 配置PB6为复用推挽输出
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP; // 复用推挽输出
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    // 配置TIM4时基参数
    TIM_TimeBaseStruct.TIM_Period =19999;          // 自动重装值
    TIM_TimeBaseStruct.TIM_Prescaler =71;              // 预分频器
    TIM_TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1;       // 时钟分频
    TIM_TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;  // 向上计数
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStruct);

    // 配置TIM4_CH1 PWM模式
    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;            // PWM模式1
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;// 输出使能
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;     // 高电平有效
    TIM_OC1Init(TIM4, &TIM_OCInitStruct);                     // 初始化CH1

    TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);         // 使能CH1预装载
    TIM_ARRPreloadConfig(TIM4, ENABLE);                       // 使能自动重装预装载
    TIM_Cmd(TIM4, ENABLE);                                    // 使能TIM4
		SG90_SetAngle(90);
}

void SG90_SetAngle(uint16_t angle)
{
    uint16_t pulse_width;
    // 角度范围限制（防止超出舵机量程）
    if (angle > 180) angle = 180;
    // 线性计算对应高电平时间：pulse_width = 500 + angle * (2000/180)
    pulse_width = 500+ angle * 11.11f;
    // 设置PWM占空比（TIM4_CH1的比较值）
    TIM_SetCompare1(TIM4, pulse_width);
}

void LightSwitch(uint8_t ON_OFF){
	switch(ON_OFF){
		case 1:SG90_SetAngle(0);break;
		case 2:SG90_SetAngle(90);break;
	}
	
}


