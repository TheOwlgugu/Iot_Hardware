#include "Power.h"
#include "Delay.h"
#include "stm32f10x.h"

/**
  * @brief  初始化电源开关和 WiFi 复位引脚
  */
void Power_Rail_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    /* 先预置输出电平，再切换到推挽输出，避免误上电或复位 */
    Power_Sensor_OFF();
    Power_Lora_OFF();
    GPIO_ResetBits(WIFI_RESET_PORT, WIFI_RESET_PIN);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin   = SENSOR_PWR_PIN | LORA_PWR_PIN | WIFI_RESET_PIN;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void Power_Sensor_ON(void)
{
    GPIO_ResetBits(SENSOR_PWR_PORT, SENSOR_PWR_PIN);
}

void Power_Sensor_OFF(void)
{
    GPIO_SetBits(SENSOR_PWR_PORT, SENSOR_PWR_PIN);
}

void Power_Lora_ON(void)
{
    GPIO_ResetBits(LORA_PWR_PORT, LORA_PWR_PIN);
}

void Power_Lora_OFF(void)
{
    GPIO_SetBits(LORA_PWR_PORT, LORA_PWR_PIN);
}

void Power_WiFi_Reset(uint32_t reset_ms, uint32_t boot_ms)
{
    GPIO_SetBits(WIFI_RESET_PORT, WIFI_RESET_PIN);
    Delay_ms(reset_ms);
    GPIO_ResetBits(WIFI_RESET_PORT, WIFI_RESET_PIN);
    Delay_ms(boot_ms);
}
