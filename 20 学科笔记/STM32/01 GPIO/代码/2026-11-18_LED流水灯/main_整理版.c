#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "delay.h"
#include "stm32f10x_rcc.h"

/* 教学整理版：LED 低电平亮，高电平灭。
 * 顺序为 PB11 -> PB10 -> PB1 -> PA5 -> PA4 -> PA3。
 * 本文件用于替换已有标准库工程的 main.c，依赖该工程的启动、时钟和 Delay。
 */
int main(void)
{
    /* GPIOA、GPIOB 都在 STM32F103 的 APB2 总线上。 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    /* 开启时钟后先预置输出锁存值为高，再切换成输出模式。
     * 这样六个 LED 进入输出模式时，先处于熄灭状态。
     */
    GPIO_SetBits(GPIOA, GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3);
    GPIO_SetBits(GPIOB, GPIO_Pin_11 | GPIO_Pin_10 | GPIO_Pin_1);

    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    /* | 合并同一端口的引脚编号；GPIO_Init 的第一个参数选择端口。 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 复用结构体，只改引脚编号，模式与速度继续沿用。 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_10 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    while (1)
    {
        /* GPIO_Write 写整个端口的输出寄存器。
         * ~ 将目标位变为 0，其余位变为 1；强制转换明确保留低 16 位。
         */
        GPIO_Write(GPIOB, (uint16_t)~0x0800); /* PB11 亮 */
        Delay(500);
        GPIO_Write(GPIOB, (uint16_t)~0x0400); /* PB10 亮，PB11 灭 */
        Delay(500);
        GPIO_Write(GPIOB, (uint16_t)~0x0002); /* PB1 亮，PB10 灭 */
        Delay(500);

        /* B 端口的输出会保持，切换到 A 端口前先熄灭 B 组。 */
        GPIO_SetBits(GPIOB, GPIO_Pin_11 | GPIO_Pin_10 | GPIO_Pin_1);

        GPIO_Write(GPIOA, (uint16_t)~0x0020); /* PA5 亮 */
        Delay(500);
        GPIO_Write(GPIOA, (uint16_t)~0x0010); /* PA4 亮，PA5 灭 */
        Delay(500);
        GPIO_Write(GPIOA, (uint16_t)~0x0008); /* PA3 亮，PA4 灭 */
        Delay(500);

        /* 下一轮从 B 端口开始，先熄灭 A 组。 */
        GPIO_SetBits(GPIOA, GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3);
    }
}
