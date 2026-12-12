#include "misc.h"
#include "stm32f10x.h"
#include "stm32f10x_exti.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stdint.h"
#include <stdint.h>

uint16_t CountNumber = 0;

void InferSensorInit(void) {
    //1.这里要配置中断的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    //exti不需要开启时钟
    

    //2.配置GPIOB
    GPIO_InitTypeDef GPIO_InitStructure = {
        .GPIO_Pin = GPIO_Pin_14,
        .GPIO_Speed = GPIO_Speed_50MHz,
        .GPIO_Mode = GPIO_Mode_IPU
    };
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    //3.EXTI的配置
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource14);
    EXTI_InitTypeDef EXTI_InitStructure = {
        .EXTI_Line = EXTI_Line14,//选择中断线路
        .EXTI_LineCmd = ENABLE,//开启中断
        .EXTI_Mode = EXTI_Mode_Interrupt,//开启中断
        .EXTI_Trigger = EXTI_Trigger_Falling//选择上升沿或者下降沿都触发
    };
    EXTI_Init(&EXTI_InitStructure);
    
    //4.配置NVIC
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStruct = {
        .NVIC_IRQChannel = EXTI15_10_IRQn, // 10 - 15号都在10内
        .NVIC_IRQChannelCmd = ENABLE,
        .NVIC_IRQChannelPreemptionPriority = 1,
        .NVIC_IRQChannelSubPriority = 1

    };
    NVIC_Init(&NVIC_InitStruct);
}

uint16_t InferSensor_Get(void) {
    return CountNumber;
}
//配置中断函数
void EXTI15_10_IRQHandler(void) { //命名源来自于启动文件
    if(EXTI_GetITStatus(EXTI_Line14) == SET) {

        CountNumber ++;
        EXTI_ClearITPendingBit(EXTI_Line14);
    }
} 
uint8_t InferSensorGet(void) {
    return(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14));

}