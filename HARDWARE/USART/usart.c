#include "usart.h"

void USART_Custom_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStrutre;
	
	CUSTOM_USART_APBxClkCmd(CUSTOM_USART_CLK, ENABLE);
	CUSTOM_USART_GPIO_APBxClkCmd(CUSTOM_USART_GPIO_CLK, ENABLE);
	
	// 将USART Tx的GPIO配置为推挽复用模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = CUSTOM_USART_TX_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(CUSTOM_USART_TX_GPIO_PORT, &GPIO_InitStructure);
	
	// 将USART Rx的GPIO配置为浮空输入模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = CUSTOM_USART_RX_GPIO_PIN;
	GPIO_Init(CUSTOM_USART_RX_GPIO_PORT, &GPIO_InitStructure);
	
	USART_InitStrutre.USART_BaudRate = CUSTOM_USART_BaudRate;
	USART_InitStrutre.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStrutre.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStrutre.USART_Parity = USART_Parity_No;
	USART_InitStrutre.USART_StopBits = USART_StopBits_1;
	USART_InitStrutre.USART_WordLength = USART_WordLength_8b;
	USART_Init(CUSTOM_USARTx, &USART_InitStrutre); //初始化串口1
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启串口接受中断
	USART_Cmd(CUSTOM_USARTx, ENABLE);// 使能串口
}

//重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
		/* 发送一个字节数据到串口 */
		USART_SendData(USART1, (uint8_t) ch);
		
		/* 等待发送完毕 */
		while (USART_GetFlagStatus(CUSTOM_USARTx, USART_FLAG_TXE) == RESET);		
	
		return ch;
}

//重定向c库函数scanf到串口，重写向后可使用scanf、getchar等函数
int fgetc(FILE *f)
{
		/* 等待串口输入数据 */
		while (USART_GetFlagStatus(CUSTOM_USARTx, USART_FLAG_RXNE) == RESET);

		return (int)USART_ReceiveData(CUSTOM_USARTx);
}
