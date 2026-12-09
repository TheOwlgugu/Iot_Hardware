#include "SoilMode.h"

#define SOIL_ADC_CHANNEL   ADC_Channel_1
#define SOIL_SAMPLES       16

/*
 * 两点标定：空气、水中各测一次 raw，填到这里。
 * 电容式一般"越干 raw 越大，越湿 raw 越小"。
 * 先烧录看串口 [SOIL] raw=... 再改这两个值。
 */
#define SOIL_RAW_AIR       614
#define SOIL_RAW_WATER     345

void SoilMode_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);          /* 72MHz / 6 = 12MHz */

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Pin  = GPIO_Pin_1;
    gpio.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &gpio);

    ADC_DeInit(ADC1);

    ADC_InitTypeDef adc;
    adc.ADC_Mode               = ADC_Mode_Independent;
    adc.ADC_ScanConvMode       = DISABLE;
    adc.ADC_ContinuousConvMode = DISABLE;
    adc.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    adc.ADC_DataAlign          = ADC_DataAlign_Right;
    adc.ADC_NbrOfChannel       = 1;
    ADC_Init(ADC1, &adc);

    ADC_Cmd(ADC1, ENABLE);

    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1));
}

uint16_t SoilMode_ReadRaw(void)
{
    uint32_t sum = 0;

    for (uint8_t i = 0; i < SOIL_SAMPLES; i++)
    {
        ADC_RegularChannelConfig(ADC1, SOIL_ADC_CHANNEL, 1, ADC_SampleTime_239Cycles5);
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);
        while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);
        sum += ADC_GetConversionValue(ADC1);
    }

    return (uint16_t)(sum / SOIL_SAMPLES);
}

uint8_t SoilMode_Read(float *percent, uint16_t *raw)
{
    uint16_t r = SoilMode_ReadRaw(); 
    float p;

    if (raw) *raw = r;

    if (r >= SOIL_RAW_AIR)        p = 0.0f;
    else if (r <= SOIL_RAW_WATER) p = 100.0f;
    else p = (float)(SOIL_RAW_AIR - r) * 100.0f / (float)(SOIL_RAW_AIR - SOIL_RAW_WATER);

    if (p < 0.0f)   p = 0.0f;
    if (p > 100.0f) p = 100.0f;

    if (percent) *percent = p;
    return 1;
}
