#include "stm32f10x.h"
#include "led.h"
#include "delay.h"
#include "key.h"

uint8_t KeyNum = 0;


int main(void)
{
	LED_Init();
	Key_Init();

	while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1) {
			// LED1_ON();
			LED1_Turn();

		}
		if(KeyNum == 2) {
			// LED1_OFF();
			LED2_Turn();
			
		}

	}
}