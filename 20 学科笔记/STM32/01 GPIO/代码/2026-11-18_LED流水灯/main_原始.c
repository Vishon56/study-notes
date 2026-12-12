#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "delay.h"
#include "stm32f10x_rcc.h"

int main(void) {
	//流程
	//1.配置时钟
	//2.初始化结构体
	//3.初始化gpio

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//完成一次绑定
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 |GPIO_Pin_3; //绑定多引脚的方法（按位或）
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_10 |GPIO_Pin_1;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	


	while (1) {
		GPIO_Write(GPIOB, ~0x0800); // ~按位取反
		Delay(500);
		GPIO_Write(GPIOB, ~0x0400);
		Delay(500);
		GPIO_Write(GPIOB, ~0x0002);
		Delay(500);
		GPIO_Write(GPIOA, ~0x0020); // ~按位取反
		Delay(500);
		GPIO_Write(GPIOA, ~0x0010);
		Delay(500);
		GPIO_Write(GPIOA, ~0x0008);
		Delay(500);
	}
}