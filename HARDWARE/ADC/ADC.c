#include "ADC.h"
#include "delay.h"
#include "timer.h"
#include "oled.h"
#include "led.h"
#include "OtherDev.h"
#include "UserData.h"

#define LIGHT_MAX_ADC 4000  // 无光照（遮挡）时的ADC最大值
#define LIGHT_MIN_ADC 200   // 强光下的ADC最小值


void ADC1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;

    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);  // 设置ADC时钟为PCLK2的6分频，即72MHz/6 = 12MHz

    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 |GPIO_Pin_1|GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    
    //ADC_DeInit(ADC1);
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;  // 非扫描模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;  // 单次转换模式
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;  // 软件触发转换
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;  // 右对齐
    ADC_InitStructure.ADC_NbrOfChannel = 1;  // 转换通道数目
    ADC_Init(ADC1, &ADC_InitStructure);

    // 使能ADC1
    ADC_Cmd(ADC1, ENABLE);

    // 复位校准
    ADC_ResetCalibration(ADC1);
    // 等待复位校准完成
    while (ADC_GetResetCalibrationStatus(ADC1)==SET);
    // 开始校准
    ADC_StartCalibration(ADC1);
    // 等待校准完成
    while (ADC_GetCalibrationStatus(ADC1)==SET);
}

// 读取ADC值函数
uint16_t Get_ADC(uint8_t ADC_Channel) {
    // 配置要读取的通道
    ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime_55Cycles5);
    // 启动软件转换
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);

    // 等待转换完成
    while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));

    // 返回转换结果
    return ADC_GetConversionValue(ADC1);
}

static uint16_t ADC_Median_Avg(uint8_t ch, uint8_t sample_cnt)
{
    if(sample_cnt % 2 == 0) sample_cnt = 5; // 强制奇数个采样（3/5次）
    uint16_t adc_buf[5] = {0}; // 最多5次采样，足够满足精度
    uint8_t i, j;
    uint16_t temp;
    for(i = 0; i < sample_cnt; i++)
    {
        adc_buf[i] = Get_ADC(ch);
        Time3_delay(); 
    }
    for(i = 0; i < sample_cnt-1; i++)
    {
        for(j = 0; j < sample_cnt-1-i; j++)
        {
            if(adc_buf[j] > adc_buf[j+1])
            {
                temp = adc_buf[j];
                adc_buf[j] = adc_buf[j+1];
                adc_buf[j+1] = temp;
            }
        }
    }
    return adc_buf[sample_cnt/2];
}

void MQ135_GetData_PPM(void)
{
    const int adc1_max = 4095;
    uint16_t adc1_new = ADC_Median_Avg(ADC_Channel_1, 5); 
    sensorData.air = ((float)adc1_new * 100.f) / (float)adc1_max;
    
    OLED_ShowNum(4,10,sensorData.air,3);
}

void Get_Adc_TR(void)
{
    uint16_t temp_avrg = ADC_Median_Avg(ADC_Channel_0, 5); 
    sensorData.tr = (4092 - temp_avrg) * 100 / 3292.0f;
    if(sensorData.tr > 100) sensorData.tr = 100;
    OLED_ShowNum(3, 10, sensorData.tr, 2 ); 
}

void Get_LDRdata(void)
{
    float voltage = ADC_Median_Avg(ADC_Channel_4, 5); 
    voltage = (voltage > LIGHT_MAX_ADC) ? LIGHT_MAX_ADC : voltage;
    voltage = (voltage < LIGHT_MIN_ADC) ? LIGHT_MIN_ADC : voltage;
    static const float light_den = LIGHT_MAX_ADC - LIGHT_MIN_ADC;
    sensorData.lux = (LIGHT_MAX_ADC - voltage) * 100 / light_den;
    sensorData.lux = (sensorData.lux > 100) ? 100 : sensorData.lux;
    OLED_ShowNum(1,8,sensorData.lux,3);
}



