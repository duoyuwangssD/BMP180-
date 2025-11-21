#ifndef __IIC_H__
#define __IIC_H__

#include "stm32f10x.h"


//PB10  -->  SCL
//PB11  -->  SDA

////////////////////
//
// 硬件IIC
//
////////////////////

//IIC选择
#define IICx                  I2C2
#define IIC_APBxClkCmd        RCC_APB1PeriphClockCmd
#define IIC_APBxClk           RCC_APB1Periph_I2C2

//SCL引脚
#define IIC_SCL_APBxClkCmd    RCC_APB2PeriphClockCmd
#define IIC_SCL_APBxClk       RCC_APB2Periph_GPIOB
#define IIC_SCL_PORT          GPIOB
#define IIC_SCL_PIN           GPIO_Pin_10

//SDA引脚
#define IIC_SDA_APBxClkCmd    RCC_APB2PeriphClockCmd
#define IIC_SDA_APBxClk       RCC_APB2Periph_GPIOB
#define IIC_SDA_PORT          GPIOB
#define IIC_SDA_PIN           GPIO_Pin_11


void IICx_Init(void);
uint8_t IIC_SendByte(u8 AddWrite, u8 data);
uint8_t IIC_SendTwoByte(u8 AddWrite, u8 data_one, u8 data_two);
uint8_t IIC_ReadOneByte(u8 AddRead);
uint16_t IIC_ReadTwoByte(u8 AddRead);


////////////////////
//
// 软件IIC
//
////////////////////

//SCL引脚
#define IIC_Soft_SCL_APBxClkCmd    RCC_APB2PeriphClockCmd
#define IIC_Soft_SCL_APBxClk       RCC_APB2Periph_GPIOB
#define IIC_Soft_SCL_PORT          GPIOB
#define IIC_Soft_SCL_PIN           GPIO_Pin_10

//SDA引脚
#define IIC_Soft_SDA_APBxClkCmd    RCC_APB2PeriphClockCmd
#define IIC_Soft_SDA_APBxClk       RCC_APB2Periph_GPIOB
#define IIC_Soft_SDA_PORT          GPIOB
#define IIC_Soft_SDA_PIN           GPIO_Pin_11

void IIC_SoftWare_Init(void);
void IIC_Start(void);
void IIC_Stop(void);
u8 IIC_Wait_Ack(void);
void IIC_Ack(void);
void IIC_NAck(void);
void IIC_Soft_SendByte(u8 Data);
u8 IIC_Soft_ReadByte(u8 ack);

#endif
