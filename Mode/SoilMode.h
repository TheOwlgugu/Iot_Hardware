#ifndef __SOILMODE_H
#define __SOILMODE_H

#include "stm32f10x.h"

/* 电容式土壤湿度：PA1 = ADC1_IN1，输出百分比 0-100 */
void     SoilMode_Init(void);
uint16_t SoilMode_ReadRaw(void);
uint8_t  SoilMode_Read(float *percent, uint16_t *raw);

#endif
