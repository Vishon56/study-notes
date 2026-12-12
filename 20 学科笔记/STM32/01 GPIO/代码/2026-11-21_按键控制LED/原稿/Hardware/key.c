#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include <stdint.h>
#include "delay.h"

void Key_Init(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure = {
        .GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_1,
        .GPIO_Speed = GPIO_Speed_50MHz, // 输出速度，输入模式不使用
        .GPIO_Mode = GPIO_Mode_IPU
    };
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}//按键的初始化

uint8_t Key_GetNum(void) {
    uint8_t KeyNumber = 0;
    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0) {
        Delay(20);
        while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0);
        //如果一直按下就卡在这个循环里
        Delay(20);
        KeyNumber = 1;

        //消除按键抖动
    }

    if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0) {
        Delay(20);
        while(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_11) == 0);
        //如果一直按下就卡在这个循环里
        Delay(20);
        KeyNumber = 2;

        //消除按键抖动
    }



    return KeyNumber;

}