#include "stm32f10x.h"
#include "OLED.h"
#include "InferSensor.h"
#include "Encoder.h"


int16_t Num;
int main(void)
{
	OLED_Init();
	InferSensorInit();
	EncoderSensorInit();
	
	OLED_ShowString(1, 1, "Count1:");
	OLED_ShowString(3, 1, "Count2:");
	
	
	while(1)
	{
		Num += EncoderSensor_Get();
		OLED_ShowNum(2, 1, InferSensor_Get(), 5);
		OLED_ShowNum(4, 1, Num, 5);
	}
}
