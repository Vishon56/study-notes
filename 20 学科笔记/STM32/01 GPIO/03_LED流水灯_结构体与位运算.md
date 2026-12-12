---
tags: [STM32, GPIO, LED, 标准外设库, 位运算]
类型: 实验学习笔记
创建: 2026-11-18
更新: 2026-11-18
芯片: STM32F103C8T6
工程: colored_led
状态: 已整理，待手推与实测
---

# 六个 LED 流水灯：结构体配置与位运算

本篇整理这次手写标准外设库代码和连续提问，重点是多引脚配置、结构体是否绑定端口、十六进制、按位取反，以及两个端口之间的流水灯切换。

返回 [STM32 学习入口](../README.md)。前置阅读为 [GPIO 的八种工作模式](01_GPIO的八种工作模式.md) 和 [GPIO 输出实验](02_GPIO输出实验.md)。

## 1. 这次程序要实现什么

六个输出引脚按下面的顺序循环，每一步保持约 500 ms，预期一次只有一颗 LED 亮。

```text
PB11 → PB10 → PB1 → PA5 → PA4 → PA3 → 回到 PB11
```

| 组别 | 使用的引脚 | 模式 | 亮灭约定 |
| --- | --- | --- | --- |
| GPIOB | PB11、PB10、PB1 | 通用推挽输出 | 低电平亮，高电平灭 |
| GPIOA | PA5、PA4、PA3 | 通用推挽输出 | 低电平亮，高电平灭 |

> [!important] 先确认 LED 的接法
> 以下解释和整理版按低电平点亮展开。例如，LED 支路由 3.3 V 经限流电阻、LED 阳极和阴极接到 GPIO，GPIO 拉低时吸收电流。推挽模式也能采用这种接法。当前实物接线与极性尚未核实，若采用高电平点亮，程序的亮灭含义要反过来。裸 LED 每支路需串联适当限流电阻。

## 2. 原稿与整理版怎么对应

- [原始 main.c](代码/2026-11-18_LED流水灯/main_原始.c) 保存当前源文件的原始字节。聊天粘贴的 `**`、`\#`、`\~`、`&#x20;` 属于富文本显示标记，代码归档使用磁盘上的 C 源码。
- [带注释的整理版 main.c](代码/2026-11-18_LED流水灯/main_整理版.c) 保留六个引脚、推挽模式、50 MHz 档、六步顺序与 `Delay(500)`，补上初始全灭、跨端口熄灯，并显式转换取反结果为 `uint16_t`。
- 整理版是现有标准库工程的应用入口，需配合启动文件、系统时钟、标准外设库和当前 `delay.c` 使用。直接在普通桌面 C 工程中编译还缺少这些依赖。

原稿来源为 `D:/STM32/STM32_Workspace/colored_led/user/main.c`。

原稿 SHA-256 为 `C4DFD1A9C09B034FF52ED306B35EA94CD55DFD081D4847A7ED8B5212A004254D`。

## 3. 注释中的“配置时钟”具体做什么

```c
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
```

GPIOA、GPIOB 的外设时钟需要先开启，后续才能正常配置和使用这两个 GPIO 端口。在 STM32F103 中，它们由 APB2 的时钟使能控制。

| 代码部分 | 含义 |
| --- | --- |
| `RCC_APB2PeriphClockCmd` | 配置 APB2 外设的时钟使能 |
| `RCC_APB2Periph_GPIOA` | 选择 GPIOA 的时钟使能位 |
| `RCC_APB2Periph_GPIOB` | 选择 GPIOB 的时钟使能位 |
| `ENABLE` | 开启 |

这次曾误用 `RCC_AHBPeriphClockCmd`。即使参数都是整数而让编译通过，写到的总线时钟寄存器也不对。这里应使用 `RCC_APB2PeriphClockCmd`。

## 4. 结构体保存什么，“绑定”发生了吗

```c
GPIO_InitTypeDef GPIO_InitStructure = {0};
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3;
GPIO_Init(GPIOA, &GPIO_InitStructure);
```

| 项目 | 本次内容 | 作用 |
| --- | --- | --- |
| `GPIO_InitTypeDef` | 库提供的结构体类型 | 规定配置里有哪些成员 |
| `GPIO_InitStructure` | 自己创建的结构体变量 | 暂存本次要交给库函数的配置 |
| `.GPIO_Mode` | `GPIO_Mode_Out_PP` | 通用推挽输出，可主动输出高、低电平 |
| `.GPIO_Speed` | `GPIO_Speed_50MHz` | 输出速度档，表示输出驱动的速度设置 |
| `.GPIO_Pin` | 5、4、3 号位的组合 | 指定本次要配置的引脚编号 |
| `GPIO_Init(GPIOA, ...)` | 选择 A 端口 | 把结构体当时的配置应用到 PA5、PA4、PA3 |
| `&GPIO_InitStructure` | 取结构体变量的地址 | 函数通过这个地址读取成员 |

`GPIO_Speed_50MHz` 不会自动产生 50 MHz 方波。此处亮灯持续多久，由 `GPIO_Write` 的执行顺序和 `Delay(500)` 决定。慢速 LED 实验通常也可使用 2 MHz 档，整理版沿用原稿的 50 MHz 档。输出速度档的含义可对照 RM0008 的 GPIO MODE 位表。[RM0008](https://www.st.com/resource/en/reference_manual/rm0008-.pdf)

### “这两行是绑定的吗”

```c
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3;
GPIO_Init(GPIOA, &GPIO_InitStructure);
```

第一行更新结构体的成员，第二行读取当前成员并写入硬件配置寄存器。`GPIO_Init` 调用完成后，硬件保存配置，可以继续工作。

```text
结构体当前值（模式、速度、引脚编号）
               ↓ GPIO_Init(GPIOA, &GPIO_InitStructure)
GPIOA 的硬件配置寄存器

随后修改结构体
               ↓ GPIO_Init(GPIOB, &GPIO_InitStructure)
GPIOB 的硬件配置寄存器
```

所以原稿注释“完成一次绑定”更适合改为“应用本次 GPIO 配置”。结构体随后改了，已经配置好的 GPIOA 会继续保持原来的设置，直到下一次配置 GPIOA 或硬件复位。

### “结构体里的 GPIO_Pin 还要设置吗”

要设置，函数通过它知道本次要配置哪些编号的引脚。配置多个引脚时，把它赋成多个引脚宏的组合即可。

```c
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3;
GPIO_Init(GPIOA, &GPIO_InitStructure); /* PA5、PA4、PA3 */

GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_10 | GPIO_Pin_1;
GPIO_Init(GPIOB, &GPIO_InitStructure); /* PB11、PB10、PB1 */
```

第二组只修改了 `GPIO_Pin`，模式和速度沿用之前的值。若两组的编号、模式、速度全都相同，也可以复用同一份配置连续调用两次 `GPIO_Init`。

## 5. `|` 与 `||` 为什么不能混用

引脚宏是位掩码，每个引脚在数值中占一个二进制位。

```text
GPIO_Pin_5   0000 0000 0010 0000
GPIO_Pin_4   0000 0000 0001 0000
GPIO_Pin_3   0000 0000 0000 1000
按位或 |     0000 0000 0011 1000  = 0x0038
```

这就同时选中了 5、4、3 号位。A 端口的整组掩码是 `0x0038`，B 端口 11、10、1 号位的整组掩码是 `0x0C02`。

```c
/* 组合三个引脚 */
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_4 | GPIO_Pin_3;
```

`||` 判断两边是否有非零值，结果为整数 `0` 或 `1`。这些引脚宏都非零，因此原来写的 `GPIO_Pin_5 || GPIO_Pin_4 || GPIO_Pin_3` 会得到 `1`，对应 `GPIO_Pin_0` 的掩码，选中了 0 号位。

## 6. 十六进制从哪里来，怎么查

`0x` 是十六进制前缀。一个十六进制数字对应四个二进制位，`0x0800` 对应第 11 位为 1。

```text
0x0800 = 0000 1000 0000 0000
位编号从最右侧的 0 开始
```

| 本次引脚 | 宏 | 十六进制 | 二进制中为 1 的位 |
| --- | --- | --- | --- |
| PB11 | `GPIO_Pin_11` | `0x0800` | 第 11 位 |
| PB10 | `GPIO_Pin_10` | `0x0400` | 第 10 位 |
| PB1 | `GPIO_Pin_1` | `0x0002` | 第 1 位 |
| PA5 | `GPIO_Pin_5` | `0x0020` | 第 5 位 |
| PA4 | `GPIO_Pin_4` | `0x0010` | 第 4 位 |
| PA3 | `GPIO_Pin_3` | `0x0008` | 第 3 位 |

这些宏只表示编号，端口由函数中的 `GPIOA` 或 `GPIOB` 指定。`GPIO_Pin_1` 与 `GPIOA` 一起使用表示 PA1，与 `GPIOB` 一起使用表示 PB1。

在 VS Code 把光标放到 `GPIO_Pin_11`，按 **F12**，查看 `std_periph_driver/inc/stm32f10x_gpio.h` 中的宏定义。查看函数时可对 `GPIO_Write` 按 F12，到头文件后再使用“转到实现”，或在 `std_periph_driver/src/stm32f10x_gpio.c` 中搜索函数名。

## 7. `~0x0800` 为什么让 PB11 变低

`~` 是按位取反，每一位的 0、1 互换。

```text
原值的低 16 位   0000 1000 0000 0000   0x0800
取反的低 16 位   1111 0111 1111 1111   0xF7FF
                           ↑
                     第 11 位变为 0
```

```c
GPIO_Write(GPIOB, (uint16_t)~0x0800);
```

这句让 B 端口输出寄存器的第 11 位为 0，其余 15 位为 1。对于本次配置的普通推挽输出和低电平点亮接线，PB11 对应灯亮，PB10、PB1 对应灯灭。

在当前 Arm 工程中，`int` 是 32 位，`~0x0800` 先得到 `0xFFFFF7FF`，其有符号整数值为 `-2049`。`GPIO_Write` 的第二个参数是 `uint16_t`，转换后得到低 16 位 `0xF7FF`，也就是 63487。显式写 `(uint16_t)` 能直接表达保留低 16 位的意图。

同一效果还可以写成以下形式，阅读时能直接看到引脚编号。

```c
GPIO_Write(GPIOB, (uint16_t)~GPIO_Pin_11);
```

`GPIO_Write(GPIOB, 0x0000)` 会将 GPIOB 的输出寄存器清零，在本次低电平点亮接线下会使 B 组的三颗灯同时亮。`0xFFFF` 则把低 16 位全置 1，B 组熄灭。

## 8. `GPIO_Init`、`GPIO_Write`、`GPIO_SetBits` 分别做什么

| 函数 | 本次用途 | 影响范围 |
| --- | --- | --- |
| `GPIO_Init(GPIOx, &配置)` | 配置模式、速度、选中的引脚 | 配置结构体中指定的引脚 |
| `GPIO_Write(GPIOx, 数值)` | 写整个端口的输出数据 | 整个端口的 16 个输出位 |
| `GPIO_WriteBit(GPIOx, 引脚, Bit_SET/Bit_RESET)` | 控制一个输出位 | 指定的单个引脚 |
| `GPIO_SetBits(GPIOx, 引脚组合)` | 将选中的输出位置 1 | 选中的一个或多个引脚 |
| `GPIO_ResetBits(GPIOx, 引脚组合)` | 将选中的输出位清零 | 选中的一个或多个引脚 |

查本机 `GPIO_Write` 的实现可以看到 `GPIOx->ODR = PortVal;`，`ODR` 就是输出数据寄存器。`GPIO_InitStructure.GPIO_Pin` 不会限制后续 `GPIO_Write` 的写入范围。因此完整端口写入也会改其他输出锁存位，别的普通输出引脚可能受影响。以后同一端口接了其他设备，要根据需要使用 `GPIO_SetBits`、`GPIO_ResetBits` 等只修改选定位的接口。

## 9. 原稿为什么会同时亮两颗

同一端口内，下一条 `GPIO_Write` 会把上一次的低位改成高位，所以 B 组内部能依次切换。

```text
写 B，PB11 为低 → PB11 亮
再写 B，PB10 为低 → PB10 亮，PB11 灭
再写 B，PB1 为低 → PB1 亮，PB10 灭
```

接着写 A 时，B 端口的寄存器保持原值，PB1 就继续亮着。

| 原稿步骤 | B 组保持低电平的引脚 | A 组保持低电平的引脚 | 低电平点亮时的现象 |
| --- | --- | --- | --- |
| 第一次执行 B 三步 | 依次 PB11、PB10、PB1 | 未显式设置初值 | 复位后若 A 的输出锁存位仍为 0，A 三灯也会亮 |
| 随后写 `GPIOA, ~0x0020` | PB1 | PA5 | PB1、PA5 同时亮 |
| 随后写 `GPIOA, ~0x0010` | PB1 | PA4 | PB1、PA4 同时亮 |
| 随后写 `GPIOA, ~0x0008` | PB1 | PA3 | PB1、PA3 同时亮 |
| 下一轮回到 B 三步 | 依次 PB11、PB10、PB1 | PA3 | PA3 继续亮着 |

整理版补三处操作。

1. 开启 GPIO 时钟后，先用 `GPIO_SetBits` 预置六个引脚的输出锁存位为 1，再配置推挽输出，初始全灭。
2. B 组三步完成后，把 B 组三个输出位置 1，再开始 A 组。
3. A 组三步完成后，把 A 组三个输出位置 1，再进入下一轮。

| 整理版的保持阶段 | 唯一低电平引脚 | 其余五个引脚 | 持续时间 |
| --- | --- | --- | --- |
| 1 | PB11 | 高电平 | 约 500 ms |
| 2 | PB10 | 高电平 | 约 500 ms |
| 3 | PB1 | 高电平 | 约 500 ms |
| 4 | PA5 | 高电平 | 约 500 ms |
| 5 | PA4 | 高电平 | 约 500 ms |
| 6 | PA3 | 高电平 | 约 500 ms |

每轮约 3 秒。A、B 两个端口之间先灭后亮，会有几条指令时间的全灭间隔，没有额外添加 500 ms 的全灭等待。

## 10. 完整整理代码

下列代码与 [带注释的整理版源码](代码/2026-11-18_LED流水灯/main_整理版.c) 一致，可对照每一行理解。

```c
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
```

## 11. 本次报错与以后查错的顺序

| 现象或日志 | 本次原因 | 对应检查 |
| --- | --- | --- |
| `use of logical '||' with constant operand` | 合并引脚用了逻辑或 | 改用按位或 `|` |
| `call to undeclared function 'Delay_ms'` | 当前延时库没有这个函数声明 | `delay.h` 提供毫秒函数 `Delay`，使用 `Delay(500)` |
| 一轮中多灯常亮 | 切换端口时，旧端口还保持低电平 | 先熄灭旧端口，再写新端口 |
| 程序编译通过但灯不动 | 还可能涉及下载、接线、极性、程序是否运行 | 分别核对，不从编译成功推断实物成功 |

`DelayUs` 的单位是微秒，`DelayUs(500)` 约为 0.5 ms。编译器提示“did you mean DelayUs”只是在找名字相近的候选，选择接口还要看头文件的功能和单位。

保存 → 构建 → 下载 → 运行 → 观察，是需要分别确认的步骤。当前 `colored_led/.vscode/uv4.log` 记录过 `Programming Done` 与 `Verify OK`，但这不能证明后来整理的代码已下载，也不能替代六颗灯的实物观察。

## 12. 资料与验证记录

- 位掩码与库行为来自当前工程的 `std_periph_driver/inc/stm32f10x_gpio.h`、`std_periph_driver/src/stm32f10x_gpio.c` 和 RCC 源码。
- 延时函数名与单位来自当前工程 `my_lib/delay.h`、`my_lib/delay.c`。
- GPIO 配置、输出寄存器和速度档可查 RM0008 第 9 章，APB2 外设时钟使能可查 RCC 章节的 `RCC_APB2ENR`。参考的是 STM32F1 的寄存器定义。[RM0008 中文版](https://www.st.com/resource/zh/reference_manual/cd00171190-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)
- 原稿副本与实际 `main.c` 的 SHA-256 一致，归档期间实际源文件保持原值。
- 整理版使用当前标准库工程配置在临时目录执行 Keil 原生 Rebuild，得到 **0 错误、3 个原有未使用参数警告**，生成 AXF 与 HEX。
- 按整理版实际语句模拟连续两轮，共 12 个保持阶段，顺序均为 PB11 → PB10 → PB1 → PA5 → PA4 → PA3，每阶段只有六个目标引脚中的一个为低电平。此检查核对软件写入状态，电流与亮度要由实物验证。
- 笔记和索引中的 14 个相对文件链接已核对，正文完整代码与整理版 `.c`、编译用副本一致。构建日志和检查记录在 `D:/Obsidian/tmp/led-note-20261118/`。
- 整理版尚未烧录，Obsidian 阅读视图尚未人工验排。实物接线极性、六灯效果、用户独立掌握状态仍待确认。

## 13. 下次复习时手推

1. 将 `GPIO_InitStructure.GPIO_Pin` 改成 `GPIO_Pin_1`，但没有再调用 `GPIO_Init`，已配置的 PA5 会发生什么？
2. `GPIO_Pin_11 | GPIO_Pin_10 | GPIO_Pin_1` 的十六进制值是多少？换成 `||` 又是多少？
3. `GPIO_Write(GPIOB, (uint16_t)~GPIO_Pin_11)` 执行后，再写 GPIOA，PB11 为什么保持原来的电平？

学习状态记为“已接触并整理”，完成手推和实际验证后再补充新的学习证据。
