#ifndef __POWER_H
#define __POWER_H

#include "stm32f10x.h"

/* 传感器 + OLED 总电源：PB0，P-MOS 高边，低电平导通 */
#define SENSOR_PWR_PORT   GPIOB
#define SENSOR_PWR_PIN    GPIO_Pin_0

/* LoRa 电源：PB1，1M 上拉到 3.3V，默认关断；低电平导通 */
#define LORA_PWR_PORT     GPIOB
#define LORA_PWR_PIN      GPIO_Pin_1

/* PB5 高电平使 NMOS 导通，拉低 ESP8266 的 EN */
#define WIFI_RESET_PORT   GPIOB
#define WIFI_RESET_PIN    GPIO_Pin_5

void Power_Rail_Init(void);

void Power_Sensor_ON(void);
void Power_Sensor_OFF(void);
void Power_Lora_ON(void);
void Power_Lora_OFF(void);

/* V3.0: hold PB5 high, then allow the ESP8266 to boot. */
void Power_WiFi_Reset(uint32_t reset_ms, uint32_t boot_ms);

#endif
