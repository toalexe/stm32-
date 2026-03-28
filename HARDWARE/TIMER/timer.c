#include "sys.h"
#include "timer.h"

void TIM2_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    // 1. 使能TIM2时钟（APB1总线，时钟频率72MHz）
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    // 2. 配置TIM2时基参数
    TIM_TimeBaseStructure.TIM_Period = 199;        // 自动重装值：2000（计数到2000溢出）
    TIM_TimeBaseStructure.TIM_Prescaler = 7199;     // 预分频器：7200（72MHz/7200=10kHz）
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // 时钟不分频
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数模式
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
    // 5. 使能TIM2
    TIM_Cmd(TIM2, ENABLE);
}

void TIM3_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    // 1. 使能TIM3时钟（TIM3挂载在APB1总线，时钟频率72MHz）
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    TIM_TimeBaseStructure.TIM_Period = 4999;          // 自动重载值
    TIM_TimeBaseStructure.TIM_Prescaler = 71;         // 预分频器（72MHz/(71+1)=1MHz）
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // 时钟不分频
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // 向上计数模式
    // TIM3是通用定时器，无RepetitionCounter成员（无需配置）
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
    
    // 3. 使能TIM3计数器
    TIM_Cmd(TIM3, ENABLE);
}

void Time3_delay(void)
{
   TIM_Cmd(TIM3, ENABLE);
   while (TIM_GetFlagStatus(TIM3, TIM_FLAG_Update) == RESET);
   TIM_ClearFlag(TIM3, TIM_FLAG_Update);
   TIM_Cmd(TIM3, DISABLE);
}

void Time2_delay(void)
{
   TIM_Cmd(TIM2, ENABLE);
   while (TIM_GetFlagStatus(TIM2, TIM_FLAG_Update) == RESET);
   TIM_ClearFlag(TIM2, TIM_FLAG_Update);
   TIM_Cmd(TIM2, DISABLE);
}
