---
tags: [STM32, GPIO, 按键, LED, C语言, 模块化]
类型: 实验学习笔记
创建: 2026-11-21
更新: 2026-11-21
芯片: STM32F103C8T6
工程: key-control-light
状态: 已整理，编译通过，待实板与自测
---

# 按键控制双 LED：上拉输入、消抖与状态翻转

[返回 STM32 学习入口](../README.md) · [GPIO 八种工作模式](01_GPIO的八种工作模式.md) · [结构体与位运算](03_LED流水灯_结构体与位运算.md)

## 1. 本次保存的是哪一版

来源：`D:/STM32/STM32_Workspace/key-control-light`。本篇以归档时的磁盘源码为准：主循环已经从开/关 LED1 改为 **1号键翻转LED1、2号键翻转LED2**，不是之前的中间版本。

> [!info] 原稿与学习状态
> 原工程不改写。文末内嵌完整的 main、key、led 五个应用文件；同目录“代码”中保存源码、依赖库、启动文件与构建配置的字节副本及 SHA-256 清单，不重复保存字体转换工具、字体资源和旧构建产物。
> 本次只验证编译，不把“助手修复/编译通过”当成独立掌握，也不把代码中的电平约定当成已经实测的接线事实。

## 2. 引脚与预期行为

| 功能 | 引脚 | 配置 | 代码采用的约定 |
|---|---|---|---|
| LED1 | PA1 | 推挽输出 | 低电平亮，高电平灭 |
| LED2 | PA2 | 推挽输出 | 低电平亮，高电平灭 |
| 按键1 | PB1 | 上拉输入 IPU | 按下拉低时检测为按下，返回1 |
| 按键2 | PB11 | 上拉输入 IPU | 按下拉低时检测为按下，返回2 |

这些是代码对应关系。按键需满足“按下时输入为0”的接法；LED亮灭极性、限流与实物引脚仍需现场核对。本次没有重新接线或烧录。

`LED_Init()` 先开启 GPIOA 时钟、配置 PA1/PA2，再输出高电平，按低电平点亮的接法，两灯初始都灭。
`Key_Init()` 开启 GPIOB 时钟，把 PB1/PB11 设为上拉输入。`GPIO_Speed_50MHz` 是输出速度配置项，不是按键采样频率；输入模式不靠它定时。

## 3. 按键何时产生一次动作

```text
检测输入为0 → 延时20ms → 一直等待输入恢复为1 → 再延时20ms
                         按住会停在这里
                 ↓
返回键号 → main调用对应的LED_Turn() → 电平反转
```

**本实现是在松开之后返回键号，因此翻转发生在松开之后。** 长按不会在主循环里不断翻转，因为程序一直阻塞在等待松开的 `while` 中。

`while (GPIO_ReadInputDataBit(...) == 0);` 后面的分号构成空循环体。在这里它是有意等待松开；如果误以为后面一行属于循环体，就会读错流程。

> [!warning] 这份入门消抖的边界
> 两次延时有助于避开接触抖动，但第一次延时后没有再确认一次“仍按下”，所以不能把它当成完善的抗干扰实现。等待松开期间主循环不能做其他事；两个独立 if 顺序扫描，同一次调用中第二个键也被处理时，返回值可能被覆盖成2。当前实验适合单键依次测试。

## 4. 本轮遇到的写法问题

### 结构体初始化：等号和逗号

声明时初始化可以写成：

```c
GPIO_InitTypeDef config = {
    .GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2,
    .GPIO_Speed = GPIO_Speed_50MHz,
    .GPIO_Mode = GPIO_Mode_Out_PP
};
```

花括号内部用逗号分隔成员，整个声明最后用分号。也可以先声明，再逐条写 `config.GPIO_Pin = ...;`。此前的“先声明变量，再直接写 `变量名 { ... }`”混用了两种写法；key初始化开头多出的 `1` 也属于误输入，归档版本中已移除。

### ReadOutputData 与 ReadOutputDataBit

| 函数 | 参数 | 返回含义 |
|---|---|---|
| `GPIO_ReadOutputData(GPIOA)` | 端口 | 整个端口的输出寄存器数据 |
| `GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_1)` | 端口、一个引脚 | PA1输出锁存状态，归一化为0或1 |
| `GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)` | 端口、一个引脚 | PB1的输入电平，归一化为0或1 |

此前给 `GPIO_ReadOutputData` 传两个参数会报“参数过多”。要翻转一颗LED，应读该输出位；按键则读输入位。输出寄存器的锁存值不等于已经测量了LED支路的实际电流。

当前 `LED1_Turn()` / `LED2_Turn()` 的逻辑是：读到0就写1，读到1就写0。`GPIO_Pin_1 | GPIO_Pin_2` 是选择两位引脚的掩码，不是让两个引脚编号相加计数。

### .c、.h 与 Keil 的编译名单

- `.h` 声明模块能提供哪些函数，`.c` 写函数的具体实现；`#include` 让当前源文件看到声明。
- 头文件搜索目录中有 `Hardware`，才能按文件名找到 `led.h` / `key.h`；对应 `.c` 还要进入 Keil 编译列表，函数实现才会参与链接。
- 这份按键工程是旧工程，Hardware已在本轮修复中加入；不能仅因另一工程用了新模板，就认为这里也有自动监听器。
- 当前 `key.h` 使用 `uint8_t` 却未自行包含 `<stdint.h>`；本工程因 main 先包含 `stm32f10x.h` 而能编译。以后封装头文件时，宜自行包含需要的类型定义，减少对包含顺序的依赖。本次原稿保留不改。

## 5. 当前完整应用源码

### user/main.c

[保留原稿](%E4%BB%A3%E7%A0%81/2026-11-21_%E6%8C%89%E9%94%AE%E6%8E%A7%E5%88%B6LED/%E5%8E%9F%E7%A8%BF/user/main.c)

```c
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
```

### Hardware/key.c

[保留原稿](%E4%BB%A3%E7%A0%81/2026-11-21_%E6%8C%89%E9%94%AE%E6%8E%A7%E5%88%B6LED/%E5%8E%9F%E7%A8%BF/Hardware/key.c)

```c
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
```

### Hardware/key.h

[保留原稿](%E4%BB%A3%E7%A0%81/2026-11-21_%E6%8C%89%E9%94%AE%E6%8E%A7%E5%88%B6LED/%E5%8E%9F%E7%A8%BF/Hardware/key.h)

```c
#ifndef __key_H
#define __key_H

void Key_Init(void);
uint8_t Key_GetNum(void);

#endif
```

### Hardware/led.c

[保留原稿](%E4%BB%A3%E7%A0%81/2026-11-21_%E6%8C%89%E9%94%AE%E6%8E%A7%E5%88%B6LED/%E5%8E%9F%E7%A8%BF/Hardware/led.c)

```c
#include "stm32f10x.h"
#include "stm32f10x_gpio.h"


void LED_Init(void) 
{
    //固定模板
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure = {
        .GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2,
        .GPIO_Speed = GPIO_Speed_50MHz,
        .GPIO_Mode = GPIO_Mode_Out_PP
    };

    GPIO_Init(GPIOA, &GPIO_InitStructure);
    GPIO_SetBits(GPIOA, GPIO_Pin_1 |GPIO_Pin_2);

}

void LED1_ON(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_1);
}

void LED1_OFF(void)
{
    GPIO_SetBits(GPIOA, GPIO_Pin_1);
}

void LED1_Turn(void) {
    if(GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_1) == 0) {
        GPIO_SetBits(GPIOA, GPIO_Pin_1);
    } else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_1);
    }
}
//电平反转
void LED2_Turn(void) {
    if(GPIO_ReadOutputDataBit(GPIOA, GPIO_Pin_2) == 0) {
        GPIO_SetBits(GPIOA, GPIO_Pin_2);
    } else {
        GPIO_ResetBits(GPIOA, GPIO_Pin_2);
    }
}
//电平反转
void LED2_ON(void)
{
    GPIO_ResetBits(GPIOA, GPIO_Pin_2);
}

void LED2_OFF(void)
{
    GPIO_SetBits(GPIOA, GPIO_Pin_2);
}
```

### Hardware/led.h

[保留原稿](%E4%BB%A3%E7%A0%81/2026-11-21_%E6%8C%89%E9%94%AE%E6%8E%A7%E5%88%B6LED/%E5%8E%9F%E7%A8%BF/Hardware/led.h)

```c
#ifndef __led_H
#define __led_H

void LED_Init(void);
void LED1_ON(void);
void LED1_OFF(void);
void LED2_OFF(void);
void LED2_ON(void);
void LED1_Turn(void);
void LED2_Turn(void);
#endif
```

## 6. 验证与待办

- 归档快照的完整依赖副本使用 Keil Arm Compiler 6.23 全量构建：**0错误、3个原有未使用参数警告**，生成AXF/HEX；没有在实际工程里改代码或烧录。
- 预期检查：初始两灯灭；松开PB1对应按键后只翻转LED1；松开PB11对应按键后只翻转LED2；再次操作应反转回来。实板现象尚未确认。
- [源文件及哈希清单](代码/2026-11-21_按键控制LED/源码清单.json)记录快照时间和来源。文件是归档时的版本，后续编辑实际工程不会自动覆盖本次快照。

### 待自测

1. 长按一个按键时，程序停在哪里？为什么LED不持续翻转？
2. 如果只想读PA2，为什么不能用 `GPIO_ReadOutputData(GPIOA) == 0` 代替读单个位？
3. 为什么加入 `key.h` 的搜索路径，不等于已经把 `key.c` 加入链接？
