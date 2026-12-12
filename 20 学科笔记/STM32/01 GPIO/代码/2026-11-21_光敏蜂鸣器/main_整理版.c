#include "stm32f10x.h"
#include "Buzzer.h"
#include "LightSensor.h"

int main(void)
{
	Buzzer_Init(); //初始化蜂鸣器
	LightSensorInit();
	while(1)
	{
		if(LightSensorGet() == 1) {
			Buzzer_ON();
		} else {
			Buzzer_OFF();
		}

	}
}
