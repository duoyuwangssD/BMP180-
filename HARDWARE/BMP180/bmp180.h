#ifndef __BMP180_H__
#define __BMP180_H__

#include "stm32f10x.h"
#include "iic.h"

#define oss 0

typedef struct
{
	int16_t   AC1;
	int16_t   AC2;
	int16_t   AC3;
	uint16_t  AC4;
	uint16_t  AC5;
	uint16_t  AC6;
	int16_t   B1;
	int16_t   B2;
	int16_t   MB;
	int16_t   MC;
	int16_t   MD;
	int32_t   UT;
	int32_t   UP;
	int32_t   X1;
	int32_t   X2;
	int32_t   X3;
	int32_t   B5;
	int32_t   Temperature; //温度  整数部分=Temperature/10, 小数部分=Temperature%10
	int32_t   B6;
	int32_t   B3;
	uint32_t  B4;
	int32_t   B7;
	int32_t   P;
	float     Altitude;
}Initialize_BMP180;
extern Initialize_BMP180 Calibration_BMP180;

////////////////////
//
// 硬件IIC
//
////////////////////
void BMP180_IICx_Init(void);
u8 BMP180_IICx_Read(u8 Add);
void BMP_180_Init(void);
void BMP180_IICx_Result(void);

////////////////////
//
// 软件IIC
//
////////////////////
void BMP180_Init(void);
u8 BMP180_Read(u8 Add);
void BMP180_Result(void);

#endif
