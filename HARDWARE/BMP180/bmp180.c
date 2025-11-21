#include "bmp180.h"
#include "delay.h"
#include "usart.h"
#include "math.h" //计算幂运算需要

Initialize_BMP180 Calibration_BMP180;

////////////////////
//
// 硬件IIC
//
////////////////////
/**
* @brief  初始化硬件IIC
* @param  无
* @retval 无
**/
void BMP180_IICx_Init(void)
{
	IICx_Init();
}

/**
* @brief  从BMP180读取1个字节
* @param  无
* @retval 读到的数据
**/
u8 BMP180_IICx_Read(u8 Add)
{
	u8 i;
	IIC_SendByte(0xEE, Add);
	i = IIC_ReadOneByte(0xEF);
	return i;
}

/**
* @brief  从BMP180读取2个字节16位无符号
* @param  Add读的地址
* @retval 读到的数据
**/
static uint16_t BMP180_IICxTwo_Read(u8 Add)
{
	u16 i;
	IIC_SendByte(0xEE, Add);
	i = IIC_ReadTwoByte(0xEF);
	return i;
}

/**
* @brief  初始化BMP180获取温度和压力的校准值  按照数据手册此处应该写两个函数，一个无符号16位，一个有符号16位，发现测试一个函数可以用
* @param  无
* @retval 无
**/
void BMP_180_Init(void)
{
	Calibration_BMP180.AC1 = BMP180_IICxTwo_Read(0xAA);
	Calibration_BMP180.AC2 = BMP180_IICxTwo_Read(0xAC);
	Calibration_BMP180.AC3 = BMP180_IICxTwo_Read(0xAE);
	Calibration_BMP180.AC4 = BMP180_IICxTwo_Read(0xB0);
	Calibration_BMP180.AC5 = BMP180_IICxTwo_Read(0xB2);
	Calibration_BMP180.AC6 = BMP180_IICxTwo_Read(0xB4);
	Calibration_BMP180.B1 = BMP180_IICxTwo_Read(0xB6);
	Calibration_BMP180.B2 = BMP180_IICxTwo_Read(0xB8);
	Calibration_BMP180.MB = BMP180_IICxTwo_Read(0xBA);
	Calibration_BMP180.MC = BMP180_IICxTwo_Read(0xBC);
	Calibration_BMP180.MD = BMP180_IICxTwo_Read(0xBE);
	
//	printf("AC1 = %d\r\n",Calibration_BMP180.AC1); //AC1 = 7916
//	printf("AC2 = %d\r\n",Calibration_BMP180.AC2); //AC2 = -1058
//	printf("AC3 = %d\r\n",Calibration_BMP180.AC3); //AC3 = -14505
//	printf("AC4 = %d\r\n",Calibration_BMP180.AC4); //AC4 = 33234
//	printf("AC5 = %d\r\n",Calibration_BMP180.AC5); //AC5 = 25160
//	printf("AC6 = %d\r\n",Calibration_BMP180.AC6); //AC6 = 18306
//	printf("B1 = %d\r\n",Calibration_BMP180.B1); //B1 = 6515
//	printf("B2 = %d\r\n",Calibration_BMP180.B2); //B2 = 37
//	printf("MB = %d\r\n",Calibration_BMP180.MB); //MB = -32768
//	printf("MC = %d\r\n",Calibration_BMP180.MC); //MC = -11786
//	printf("MD = %d\r\n",Calibration_BMP180.MD); //MD = 2722
}

/**
* @brief  从BMP180读取未修正的温度 地址0xF4写入0x2E 等待5ms 读取地址0xF6的数据
* @param  无
* @retval 读到的数据
**/
static int32_t BMP180_IICx_Read_UT(void)
{
	int32_t temp_T = 0;
	IIC_SendTwoByte(0xEE, 0xF4, 0x2E);
	delay_ms(5);
	IIC_SendByte(0xEE, 0xF6);
	temp_T = (int32_t)IIC_ReadTwoByte(0xEF);
	return temp_T;
}

/**
* @brief  从BMP180读取未修正的大气压 地址0xF4写入0x34(注意oss，如果为其他模式要左移6位) 等待5ms 读取地址0xF6,0xF7,0xF8的数据
* @param  无
* @retval 读到的数据
**/
static int32_t BMP180_IICx_Read_UP(void)
{
	int32_t temp_P = 0;
	IIC_SendTwoByte(0xEE, 0xF4, 0x34);
	delay_ms(5);
	IIC_SendByte(0xEE, 0xF6);
	temp_P = (int32_t)IIC_ReadTwoByte(0xEF);
	temp_P &= 0x0000FFFF;
	return temp_P;
}

/**
* @brief  用获取的参数对温度和大气压进行修正，并计算海拔
* @param  无
* @retval 数据存放在结构体中
**/
void BMP180_IICx_Result(void)
{
	Calibration_BMP180.UT = BMP180_IICx_Read_UT();
	Calibration_BMP180.UP = BMP180_IICx_Read_UP();
	
	Calibration_BMP180.X1 = ((Calibration_BMP180.UT - Calibration_BMP180.AC6) * Calibration_BMP180.AC5) >> 15;
	Calibration_BMP180.X2 = (((int32_t)Calibration_BMP180.MC) << 11) / (Calibration_BMP180.X1 + Calibration_BMP180.MD);
	Calibration_BMP180.B5 = Calibration_BMP180.X1 + Calibration_BMP180.X2;
	Calibration_BMP180.Temperature = (Calibration_BMP180.B5 + 8) >> 4;
	
	Calibration_BMP180.B6 = Calibration_BMP180.B5 - 4000;
	Calibration_BMP180.X1 = (((int32_t)Calibration_BMP180.B2) * (Calibration_BMP180.B6 * Calibration_BMP180.B6 >> 12)) >> 11;
	Calibration_BMP180.X2 = (((int32_t)Calibration_BMP180.AC2) * Calibration_BMP180.B6) >>11;
	Calibration_BMP180.X3 = Calibration_BMP180.X1 + Calibration_BMP180.X2;
	Calibration_BMP180.B3 = (((((int32_t)Calibration_BMP180.AC1) * 4 + Calibration_BMP180.X3) << oss) + 2) / 4;
	Calibration_BMP180.X1 = ((int32_t)Calibration_BMP180.AC3) * Calibration_BMP180.B6 >> 13;
	Calibration_BMP180.X2 = (((int32_t)Calibration_BMP180.B1) * (Calibration_BMP180.B6 * Calibration_BMP180.B6 >> 12)) >> 16;
	Calibration_BMP180.X3 = ((Calibration_BMP180.X1 + Calibration_BMP180.X2) + 2) >> 2;
	Calibration_BMP180.B4 = ((int32_t)Calibration_BMP180.AC4) * (uint32_t)(Calibration_BMP180.X3 + 32768) >>15;
	Calibration_BMP180.B7 = ((uint32_t)Calibration_BMP180.UP - Calibration_BMP180.B3) * (50000 >> oss);
	
	if(Calibration_BMP180.B7 < 0x80000000)
		Calibration_BMP180.P = (Calibration_BMP180.B7 * 2) / Calibration_BMP180.B4;
	else
		Calibration_BMP180.P = (Calibration_BMP180.B7 / Calibration_BMP180.B4) * 2;
	
	Calibration_BMP180.X1 = (Calibration_BMP180.P >> 8) * (Calibration_BMP180.P >> 8);
	Calibration_BMP180.X1 = (((int32_t)Calibration_BMP180.X1) * 3038) >> 16;
	Calibration_BMP180.X2 = (-7375 * Calibration_BMP180.P) >> 16;
	Calibration_BMP180.P = Calibration_BMP180.P + ((Calibration_BMP180.X1 + Calibration_BMP180.X2 + 3791) >> 4) - 390; // -390是根据手机的压强数据做的修正
	Calibration_BMP180.Altitude = 44330 * (1-pow(((Calibration_BMP180.P) / 101325.0),(1.0/5.255)));
}


////////////////////
//
// 软件IIC
//
////////////////////
/**
* @brief  从BMP180读取1个字节
* @param  无
* @retval 读到的数据
**/
u8 BMP180_Read(u8 Add)
{
	u8 temp = 0;
	
	IIC_Start();
	IIC_Soft_SendByte(0xEE);  //写地址
	IIC_Wait_Ack();
	IIC_Soft_SendByte(Add);
	IIC_Wait_Ack();
	IIC_Stop();
	IIC_Start();
	IIC_Soft_SendByte(0xEF);  //读地址
	IIC_Wait_Ack();
	temp = IIC_Soft_ReadByte(0);
	IIC_Stop();
	return temp;
}

/**
* @brief  从BMP180读取2个字节16位无符号
* @param  Add读的地址
* @retval 读到的数据
**/
uint16_t BMP180_u16_Read(u8 Add)
{
	u16 temp;
	
	IIC_Start();
	IIC_Soft_SendByte(0xEE);  //写地址
	IIC_Wait_Ack();
	IIC_Soft_SendByte(Add);
	IIC_Wait_Ack();
	IIC_Stop();
	IIC_Start();
	IIC_Soft_SendByte(0xEF);  //读地址
	IIC_Wait_Ack();
	temp = IIC_Soft_ReadByte(1);
	temp <<= 8;
	temp |= IIC_Soft_ReadByte(0);
	IIC_Stop();
	return temp;
}

/**
* @brief  从BMP180读取2个字节16位有符号
* @param  无
* @retval 读到的数据
**/
int16_t BMP180_int16_t_Read(u8 Add)
{
	int16_t temp;
	
	IIC_Start();
	IIC_Soft_SendByte(0xEE);  //写地址
	IIC_Wait_Ack();
	IIC_Soft_SendByte(Add);
	IIC_Wait_Ack();
	IIC_Stop();
	IIC_Start();
	IIC_Soft_SendByte(0xEF);  //读地址
	IIC_Wait_Ack();
	temp = IIC_Soft_ReadByte(1);
	temp <<= 8;
	temp |= IIC_Soft_ReadByte(0);
	IIC_Stop();
	return temp;
}

/**
* @brief  初始化BMP180获取温度和压力的校准值
* @param  无
* @retval 无
**/
void BMP180_Init(void)
{
	Calibration_BMP180.AC1 = BMP180_int16_t_Read(0xAA);
	Calibration_BMP180.AC2 = BMP180_int16_t_Read(0xAC);
	Calibration_BMP180.AC3 = BMP180_int16_t_Read(0xAE);
	Calibration_BMP180.AC4 = BMP180_u16_Read(0xB0);
	Calibration_BMP180.AC5 = BMP180_u16_Read(0xB2);
	Calibration_BMP180.AC6 = BMP180_u16_Read(0xB4);
	Calibration_BMP180.B1 = BMP180_int16_t_Read(0xB6);
	Calibration_BMP180.B2 = BMP180_int16_t_Read(0xB8);
	Calibration_BMP180.MB = BMP180_int16_t_Read(0xBA);
	Calibration_BMP180.MC = BMP180_int16_t_Read(0xBC);
	Calibration_BMP180.MD = BMP180_int16_t_Read(0xBE);
	
//	printf("AC1 = %d\r\n",Calibration_BMP180.AC1); //AC1 = 7916
//	printf("AC2 = %d\r\n",Calibration_BMP180.AC2); //AC2 = -1058
//	printf("AC3 = %d\r\n",Calibration_BMP180.AC3); //AC3 = -14505
//	printf("AC4 = %d\r\n",Calibration_BMP180.AC4); //AC4 = 33234
//	printf("AC5 = %d\r\n",Calibration_BMP180.AC5); //AC5 = 25160
//	printf("AC6 = %d\r\n",Calibration_BMP180.AC6); //AC6 = 18306
//	printf("B1 = %d\r\n",Calibration_BMP180.B1); //B1 = 6515
//	printf("B2 = %d\r\n",Calibration_BMP180.B2); //B2 = 37
//	printf("MB = %d\r\n",Calibration_BMP180.MB); //MB = -32768
//	printf("MC = %d\r\n",Calibration_BMP180.MC); //MC = -11786
//	printf("MD = %d\r\n",Calibration_BMP180.MD); //MD = 2722
}

/**
* @brief  从BMP180读取未修正的温度 地址0xF4写入0x2E 等待5ms 读取地址0xF6的数据
* @param  无
* @retval 读到的数据
**/
static int32_t BMP180_Read_UT(void)
{
	int32_t temp_T = 0;
	IIC_Start();
	IIC_Soft_SendByte(0xEE);
	IIC_Wait_Ack();
	
	IIC_Soft_SendByte(0xF4);
	IIC_Wait_Ack();
	
	IIC_Soft_SendByte(0x2E);
	IIC_Wait_Ack();
	IIC_Stop();
	
	delay_ms(5);
	
	temp_T = (int32_t)BMP180_int16_t_Read(0xF6);
	return temp_T;
}

/**
* @brief  从BMP180读取未修正的大气压 地址0xF4写入0x34(注意oss，如果为其他模式要左移6位) 等待5ms 读取地址0xF6,0xF7,0xF8的数据
* @param  无
* @retval 读到的数据
**/
static int32_t BMP180_Read_UP(void)
{
	//int16_t temp = 0;
	int32_t temp_P = 0;
	IIC_Start();
	IIC_Soft_SendByte(0xEE);
	IIC_Wait_Ack();
	
	IIC_Soft_SendByte(0xF4);
	IIC_Wait_Ack();
	
	IIC_Soft_SendByte(0x34);
	IIC_Wait_Ack();
	IIC_Stop();
	
	delay_ms(5);
	
//	temp = BMP180_int16_t_Read(0xF6); //按照数据手册写的测试不能用，复制网络的代码可以使用
//	
//	temp_P = ((((int32_t)temp) << 8) | ((int32_t)BMP180_Read(0xF8))) >> (8 - oss);
//	return temp_P;
	
	temp_P = (int32_t)BMP180_int16_t_Read(0xF6);
	temp_P &= 0x0000FFFF;
	return temp_P;
}

/**
* @brief  用获取的参数对温度和大气压进行修正，并计算海拔
* @param  无
* @retval 数据存放在结构体中
**/
void BMP180_Result(void)
{
	Calibration_BMP180.UT = BMP180_Read_UT();
	Calibration_BMP180.UP = BMP180_Read_UP();
	
	Calibration_BMP180.X1 = ((Calibration_BMP180.UT - Calibration_BMP180.AC6) * Calibration_BMP180.AC5) >> 15;
	Calibration_BMP180.X2 = (((int32_t)Calibration_BMP180.MC) << 11) / (Calibration_BMP180.X1 + Calibration_BMP180.MD);
	Calibration_BMP180.B5 = Calibration_BMP180.X1 + Calibration_BMP180.X2;
	Calibration_BMP180.Temperature = (Calibration_BMP180.B5 + 8) >> 4;
	
	Calibration_BMP180.B6 = Calibration_BMP180.B5 - 4000;
	Calibration_BMP180.X1 = (((int32_t)Calibration_BMP180.B2) * (Calibration_BMP180.B6 * Calibration_BMP180.B6 >> 12)) >> 11;
	Calibration_BMP180.X2 = (((int32_t)Calibration_BMP180.AC2) * Calibration_BMP180.B6) >>11;
	Calibration_BMP180.X3 = Calibration_BMP180.X1 + Calibration_BMP180.X2;
	Calibration_BMP180.B3 = (((((int32_t)Calibration_BMP180.AC1) * 4 + Calibration_BMP180.X3) << oss) + 2) / 4;
	Calibration_BMP180.X1 = ((int32_t)Calibration_BMP180.AC3) * Calibration_BMP180.B6 >> 13;
	Calibration_BMP180.X2 = (((int32_t)Calibration_BMP180.B1) * (Calibration_BMP180.B6 * Calibration_BMP180.B6 >> 12)) >> 16;
	Calibration_BMP180.X3 = ((Calibration_BMP180.X1 + Calibration_BMP180.X2) + 2) >> 2;
	Calibration_BMP180.B4 = ((int32_t)Calibration_BMP180.AC4) * (uint32_t)(Calibration_BMP180.X3 + 32768) >>15;
	Calibration_BMP180.B7 = ((uint32_t)Calibration_BMP180.UP - Calibration_BMP180.B3) * (50000 >> oss);
	
	if(Calibration_BMP180.B7 < 0x80000000)
		Calibration_BMP180.P = (Calibration_BMP180.B7 * 2) / Calibration_BMP180.B4;
	else
		Calibration_BMP180.P = (Calibration_BMP180.B7 / Calibration_BMP180.B4) * 2;
	
	Calibration_BMP180.X1 = (Calibration_BMP180.P >> 8) * (Calibration_BMP180.P >> 8);
	Calibration_BMP180.X1 = (((int32_t)Calibration_BMP180.X1) * 3038) >> 16;
	Calibration_BMP180.X2 = (-7375 * Calibration_BMP180.P) >> 16;
	Calibration_BMP180.P = Calibration_BMP180.P + ((Calibration_BMP180.X1 + Calibration_BMP180.X2 + 3791) >> 4) - 390; // -390是根据手机的压强数据做的修正
	Calibration_BMP180.Altitude = 44330 * (1-pow(((Calibration_BMP180.P) / 101325.0),(1.0/5.255)));
}



