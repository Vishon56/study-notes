#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stdint.h"

void LightSensorInit(void) {

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    //toggle clockcmd

    GPIO_InitTypeDef GPIO_InitStructure = {
        .GPIO_Pin = GPIO_Pin_13,
        .GPIO_Speed = GPIO_Speed_50MHz,
        .GPIO_Mode = GPIO_Mode_IPU
    };

    GPIO_Init(GPIOB, &GPIO_InitStructure);

}

uint8_t LightSensorGet(void) {
    return(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13));

}