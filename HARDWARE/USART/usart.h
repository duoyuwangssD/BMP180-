#ifndef __USART_H__
#define __USART_H__

#include "stm32f10x.h"
#include <stdio.h>

//´®¿Ú1-USART1

#define CUSTOM_USART_APBxClkCmd             RCC_APB2PeriphClockCmd
#define CUSTOM_USART_CLK                    RCC_APB2Periph_USART1
#define CUSTOM_USARTx                       USART1
#define CUSTOM_USART_BaudRate               115200

//USART_GPIO
#define CUSTOM_USART_GPIO_APBxClkCmd        RCC_APB2PeriphClockCmd
#define CUSTOM_USART_GPIO_CLK               (RCC_APB2Periph_GPIOA)

#define CUSTOM_USART_TX_GPIO_PORT           GPIOA
#define CUSTOM_USART_TX_GPIO_PIN            GPIO_Pin_9
#define CUSTOM_USART_RX_GPIO_PORT           GPIOA
#define CUSTOM_USART_RX_GPIO_PIN            GPIO_Pin_10

void USART_Custom_Init(void);
	
#endif
