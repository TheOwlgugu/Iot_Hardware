#ifndef __BURNMODE_H
#define __BURNMODE_H

/* RA-08 烧录模式：关闭 USART1，释放 PA9/PA10，避免 STM32 和 USB-TTL 抢线 */
void BurnMode_Run(void);

#endif
