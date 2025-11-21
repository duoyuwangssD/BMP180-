#include "iic.h"
#include "usart.h"
#include "delay.h"

////////////////////
//
// 硬件IIC
//
////////////////////

/**
* @brief  初始化IIC
* @param  无
* @retval 无
**/
void IICx_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	I2C_InitTypeDef I2C_InitStructure;
	
	IIC_APBxClkCmd(IIC_APBxClk, ENABLE);
	IIC_SCL_APBxClkCmd(IIC_SCL_APBxClk, ENABLE);
	IIC_SDA_APBxClkCmd(IIC_SDA_APBxClk, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin = IIC_SCL_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(IIC_SCL_PORT, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	GPIO_InitStructure.GPIO_Pin = IIC_SDA_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(IIC_SDA_PORT, &GPIO_InitStructure);
	
	I2C_InitStructure.I2C_Ack = I2C_Ack_Enable; //使能应答
	I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit; //使用7位地址模式
	I2C_InitStructure.I2C_ClockSpeed = 400000; //配置SCL时钟频率,参数值不得高于 400KHz
	I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2; //高电平数据稳定，低电平数据变化 SCL 时钟线的占空比
	I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
	I2C_InitStructure.I2C_OwnAddress1 = 0x5f; //这是STM32 IIC自身设备地址，只要是总线上唯一即可
	I2C_Init(IICx, &I2C_InitStructure);
	
	I2C_Cmd(IICx, ENABLE);
}

/**
* @brief  IIC发送一个字节
* @param  data发送的数据,AddWrite写地址
* @retval 0成功。其他失败
**/
uint8_t IIC_SendByte(u8 AddWrite, u8 data)
{
	uint32_t I2CTimeout = 0x1000;
	I2C_GenerateSTART(IICx, ENABLE);
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_MODE_SELECT) == ERROR) //检测EV5事件，判断起始信号是否发送成功
	{
		if((I2CTimeout--) == 0) //等待时间超时
		{
			return 1; 
		}
	}
	I2C_Send7bitAddress(IICx, AddWrite, I2C_Direction_Transmitter); //stm32发送设备地址
	I2CTimeout = 0x1000;
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED) == ERROR) //检测EV6事件，判断设备地址是否发送成功
	{
		if((I2CTimeout--) == 0) //等待时间超时
		{
			return 2;
		}
	}
	I2C_SendData(IICx, data);
	I2CTimeout = 0x1000;
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_TRANSMITTING) == ERROR) //检测EV8事件，判断写地址是否发送成功
	{
		if((I2CTimeout--) == 0)
		{
			return 3; 
		}
	}
	I2C_GenerateSTOP(IICx, ENABLE); //数据传输完成
	return 0;
}

/**
* @brief  IIC发送两个字节
* @param  data发送的数据,AddWrite写地址
* @retval 0成功。其他失败
**/
uint8_t IIC_SendTwoByte(u8 AddWrite, u8 data_one, u8 data_two)
{
	uint32_t I2CTimeout = 0x1000;
	I2C_GenerateSTART(IICx, ENABLE);
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_MODE_SELECT) == ERROR) //检测EV5事件，判断起始信号是否发送成功
	{
		if((I2CTimeout--) == 0) //等待时间超时
		{
			return 1; 
		}
	}
	I2C_Send7bitAddress(IICx, AddWrite, I2C_Direction_Transmitter); //stm32发送设备地址
	I2CTimeout = 0x1000;
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED) == ERROR) //检测EV6事件，判断设备地址是否发送成功
	{
		if((I2CTimeout--) == 0) //等待时间超时
		{
			return 2;
		}
	}
	I2C_SendData(IICx, data_one);
	I2CTimeout = 0x1000;
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_TRANSMITTING) == ERROR) //检测EV8事件，判断写地址是否发送成功
	{
		if((I2CTimeout--) == 0)
		{
			return 3; 
		}
	}
	I2C_SendData(IICx, data_two);
	I2CTimeout = 0x1000;
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_TRANSMITTING) == ERROR) //检测EV8事件，判断写地址是否发送成功
	{
		if((I2CTimeout--) == 0)
		{
			return 3; 
		}
	}
	I2C_GenerateSTOP(IICx, ENABLE); //数据传输完成
	return 0;
}

/**
* @brief  IIC读取一个字节
* @param  AddRead读地址
* @retval 读到的数据
**/
uint8_t IIC_ReadOneByte(u8 AddRead)
{
	u8 buf;
	while(I2C_GetFlagStatus(IICx,I2C_FLAG_BUSY));
	
	I2C_GenerateSTART(IICx, ENABLE);
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_MODE_SELECT) == ERROR); //检测EV5事件，判断起始信号是否发送成功
	
	I2C_Send7bitAddress(IICx, AddRead, I2C_Direction_Receiver); //stm32发送设备地址
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED) == ERROR); //检测EV6事件，判断设备地址是否发送成功
	
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_RECEIVED)==0);
	
	I2C_AcknowledgeConfig(IICx, DISABLE);
	I2C_GenerateSTOP(IICx, ENABLE);
	buf = I2C_ReceiveData(IICx);
	
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_RECEIVED)==0);
	I2C_AcknowledgeConfig(IICx, ENABLE);
	return buf;
}

/**
* @brief  IIC读取两个字节
* @param  AddRead读地址
* @retval 读到的数据
**/
uint16_t IIC_ReadTwoByte(u8 AddRead)
{
	u16 buf;
	while(I2C_GetFlagStatus(IICx,I2C_FLAG_BUSY));
	
	I2C_GenerateSTART(IICx, ENABLE);
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_MODE_SELECT) == ERROR); //检测EV5事件，判断起始信号是否发送成功
	
	I2C_Send7bitAddress(IICx, AddRead, I2C_Direction_Receiver); //stm32发送设备地址
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED) == ERROR); //检测EV6事件，判断设备地址是否发送成功
	
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_RECEIVED)==0);
	
	buf = I2C_ReceiveData(IICx);
	I2C_AcknowledgeConfig(IICx, DISABLE);
	I2C_GenerateSTOP(IICx, ENABLE);
	while(I2C_CheckEvent(IICx, I2C_EVENT_MASTER_BYTE_RECEIVED)==0);
	buf <<= 8;
	buf |= I2C_ReceiveData(IICx);
	I2C_AcknowledgeConfig(IICx, ENABLE);
	return buf;
}

////////////////////
//
// 软件IIC
//
////////////////////

/**
* @brief  初始化IIC
* @param  无
* @retval 无
**/
void IIC_SoftWare_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	IIC_Soft_SCL_APBxClkCmd(IIC_Soft_SCL_APBxClk, ENABLE);
	IIC_Soft_SDA_APBxClkCmd(IIC_Soft_SDA_APBxClk, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = IIC_Soft_SCL_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(IIC_Soft_SCL_PORT, &GPIO_InitStructure);
	GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = IIC_Soft_SDA_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(IIC_Soft_SDA_PORT, &GPIO_InitStructure);
	GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
}

/**
* @brief  SDA设置为输出模式
* @param  无
* @retval 无
**/
static void IIC_SDA_Out(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = IIC_Soft_SDA_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(IIC_Soft_SDA_PORT, &GPIO_InitStructure);
}

/**
* @brief  SDA设置为输入模式
* @param  无
* @retval 无
**/
static void IIC_SDA_In(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = IIC_Soft_SDA_PIN;
	GPIO_Init(IIC_Soft_SDA_PORT, &GPIO_InitStructure);
}

/**
* @brief  产生起始信号  当SCL高电平时，SDA出现一个下跳沿表示I2C总线启动信号 
* @param  无
* @retval 无
**/
void IIC_Start(void)
{
	IIC_SDA_Out();
	GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	GPIO_ResetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	delay_us(3);
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
}

/**
* @brief  产生结束信号  当SCL高电平时，SDA出现一个上跳沿表示I2C总线停止信号
* @param  无
* @retval 无
**/
void IIC_Stop(void)
{
	IIC_SDA_Out();
	GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	GPIO_ResetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	delay_us(3);
	GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	delay_us(3);
}

/**
* @brief  IIC主器件等待应答信号
* @param  无
* @retval 0，接收应答成功  1，接收应答失败
**/
u8 IIC_Wait_Ack(void)
{
	u8 ErrorTime = 0;
	IIC_SDA_In();
	GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	delay_us(3);
	GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	while(GPIO_ReadInputDataBit(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN))
	{
		ErrorTime++;
		if(ErrorTime > 250)
		{
			IIC_Stop();
			return 1;
		}
	}
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	return 0;
}

/**
* @brief  IIC主器件产生应答信号
* @param  无
* @retval 无
**/
void IIC_Ack(void)
{
	IIC_SDA_Out();
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	GPIO_ResetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	delay_us(3);
	GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
}

/**
* @brief  IIC主器件产生非应答信号
* @param  无
* @retval 无
**/
void IIC_NAck(void)
{
	IIC_SDA_Out();
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
	delay_us(3);
	GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
}

/**
* @brief  IIC主器件发送一个字节
* @param  发送的字节：Data
* @retval 无
**/
void IIC_Soft_SendByte(u8 Data)
{
	u8 t;
	IIC_SDA_Out();
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	for(t=0; t<8; t++)
	{
		if((Data & 0x80) >> 7)
			GPIO_SetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
		else
			GPIO_ResetBits(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN);
		Data <<= 1;
		delay_us(3);
		GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
		delay_us(3);
		GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
		delay_us(3);
	}
}

/**
* @brief  IIC主器件读取一个字节
* @param  ack=1时，发送ACK，ack=0，发送NACK
* @retval 读到数据
**/
u8 IIC_Soft_ReadByte(u8 ack)
{
	u8 i, receive = 0;
	IIC_SDA_In();
	for(i=0; i<8; i++)
	{
		receive <<= 1;
		GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
		delay_us(3);
		GPIO_SetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
		if(GPIO_ReadInputDataBit(IIC_Soft_SDA_PORT, IIC_Soft_SDA_PIN))
			receive++;
	}
	if(!ack)
		IIC_NAck();		
	else
		IIC_Ack();
	GPIO_ResetBits(IIC_Soft_SCL_PORT, IIC_Soft_SCL_PIN);
	delay_us(3);
	return receive;
}


