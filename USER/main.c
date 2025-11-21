#include "stm32f10x.h"
#include "delay.h"
#include "usart.h"
#include "bmp180.h"

int main(void)
{
////////////////////
//
// 硬件IIC主函数
//
////////////////////
	u8 ID = 0;
	delay_init();
	USART_Custom_Init();
	BMP180_IICx_Init();
	BMP_180_Init();
	while(1)
	{
		ID = BMP180_IICx_Read(0xd0);
		BMP180_IICx_Result();
		printf("ID = %d\t  temp = %d.%dC\t   Pressure = %dPa\t   Altitude = %.5fm\r\n",ID, Calibration_BMP180.Temperature/10, Calibration_BMP180.Temperature%10, Calibration_BMP180.P, Calibration_BMP180.Altitude);
		delay_ms(5000);
	}
	
	
////////////////////
//
// 软件IIC主函数
//
////////////////////
//	u8 ID = 0;
//  delay_init();
//	IIC_SoftWare_Init();
//	USART_Custom_Init();
//	BMP180_Init();
//	while(1)
//	{
//		ID = BMP180_Read(0xd0);
//		BMP180_Result();
//		printf("ID = %d\t  temp = %d.%dC\t   Pressure = %dPa\t   Altitude = %.5fm\r\n",ID, Calibration_BMP180.Temperature/10, Calibration_BMP180.Temperature%10, Calibration_BMP180.P, Calibration_BMP180.Altitude);
//		delay_ms(5000);
//	}	
}

