#include "BurnMode.h"
#include "stm32f10x.h"
#include "Serial3.h"
#include "Power.h"
#include "Delay.h"

void BurnMode_Run(void)
{
    /* 0. RA-08 供电必须先打开，配置模式下 LoRa 电源默认是关的 */
    Power_Lora_ON();
    Delay_ms(300);

    /* 1. 关 USART1 中断和 USART，释放 PA9/PA10 */
    USART_ITConfig(USART1, USART_IT_RXNE, DISABLE);
    USART_Cmd(USART1, DISABLE);
    NVIC_DisableIRQ(USART1_IRQn);
    USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    NVIC_ClearPendingIRQ(USART1_IRQn);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef gpio;
    gpio.GPIO_Pin  = GPIO_Pin_9 | GPIO_Pin_10;
    gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &gpio);

    Serial3_SendString("\r\n[burn] USART1 isolated: PA9/PA10 high-Z\r\n");
    Serial3_SendString("[burn] IO2 -> 3.3V, reset RA-08, start download.\r\n");
    Serial3_SendString("[burn] Power-cycle STM32 to exit.\r\n");

    /* 2. 停在这里，不再驱动 RA-08 的 UART */
    while (1)
    {
        __WFI();
    }
}
