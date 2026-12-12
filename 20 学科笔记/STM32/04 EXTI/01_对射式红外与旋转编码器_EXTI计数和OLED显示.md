---
tags: [STM32, EXTI, NVIC, OLED, 对射式红外, 旋转编码器, C语言]
类型: 工程复盘与学习笔记
学习日期: 2026-11-21
创建: 2026-11-22
更新: 2026-11-22
芯片: STM32F103C8T6
工程: OLED
状态: 原稿副本编译通过，编码器恒零待实板定位，待自测
---

# 对射式红外与旋转编码器的 EXTI 计数及 OLED 显示

[返回 STM32 学习入口](../README.md) · [GPIO 八种模式](../01%20GPIO/01_GPIO的八种工作模式.md) · [OLED 行列与函数](../03%20OLED/01_OLED驱动函数_行列坐标与数字显示.md)

## 1. 这次工程做了什么

工程来自 `D:/STM32/STM32_Workspace/OLED`，对应 **2026-11-21 的学习代码**；2026-11-22 的编码器排错作为后续证据另行记录。正文按你的“时钟、GPIO、EXTI、NVIC、中断函数”注释顺序展开。完整原稿及依赖已按字节保存，课堂写法中的问题在旁边解释，原稿保留当时内容。

| 屏幕位置 | 原稿内容 | 数据含义 |
|---|---|---|
| 第1行 | `Count1:` | 对射式红外计数的标签 |
| 第2行 | `InferSensor_Get()`，5位数字 | PB14 的下降沿累计次数 |
| 第3行 | `Count2:` | 旋转编码器累计值的标签 |
| 第4行 | `Num`，5位数字 | 把编码器每次读取的增减量累加后的结果 |

> [!info] 当前验证状态
> 归档原稿在隔离副本中用 Keil AC6.23 全量构建，**0错误、96个现有警告**，生成 AXF/HEX。95个警告来自 OLED 字模数组的初始化括号，1个来自共享 button 驱动的未用参数。原工程源码与归档哈希核对一致。
> 2026-11-22 实板只读核对过固件、GPIO 和中断配置，第四行恒为 `00000` 的根因仍待接地测试及两相信号确认。源码整理、编译成功与用户独立掌握分别记录。

## 2. 三条输入线路怎样到达 OLED

![当前工程的GPIO到中断及显示链路](../assets/EXTI/oled_exti_signal_path.png)

[查看可缩放 SVG](../assets/EXTI/oled_exti_signal_path.svg)。引脚对应当前源码，图中的信号链路是原理示意。

| 功能 | 引脚与模式 | EXTI线路 | NVIC通道 | 中断入口 |
|---|---|---|---|---|
| 对射式红外输出 | PB14，上拉输入 | EXTI14 | EXTI15_10_IRQn | EXTI15_10_IRQHandler |
| 编码器A相 | PB0，上拉输入 | EXTI0 | EXTI0_IRQn | EXTI0_IRQHandler |
| 编码器B相 | PB1，上拉输入 | EXTI1 | EXTI1_IRQn | EXTI1_IRQHandler |
| OLED时钟 | PB8，开漏输出 | — | — | 软件I²C发送 |
| OLED数据 | PB9，开漏输出 | — | — | 软件I²C发送 |

PB0/PB1 的实物接线已由用户确认；A/B 是本文为了分析相位采用的命名，模块可能标成 CLK/DT。模块供电、公共端和遮挡输出极性仍须按实物核对，软件表格只证明代码采用这些引脚。

对射式传感器通过发射端与接收端之间的光路变化产生信号，物体经过光路可形成跳变。本工程配置 **下降沿 `1→0`**，因此 `CountNumber++` 对应一次满足条件的下降沿。遮挡时还是恢复光路时产生下降沿，要看模块实际输出；抖动、干扰或反复经过光路也可能多次计数。

## 3. 按你的注释配置外部中断

“申请中断”在这个标准库工程里具体落到以下步骤。先把物理引脚接入 EXTI，再允许对应 IRQ 通道被 CPU 处理。

| 你的注释步骤 | 本工程调用 | 要理解的作用 |
|---|---|---|
| 1. 配置时钟 | `RCC_APB2PeriphClockCmd(...GPIOB, ENABLE)` | 允许配置和使用 GPIOB |
| 1. 配置时钟 | `RCC_APB2PeriphClockCmd(...AFIO, ENABLE)` | 允许设置 GPIO 到 EXTI 的端口映射 |
| 2. 配置GPIOB | `GPIO_Init(GPIOB, &GPIO_InitStructure)` | 将对应引脚设为上拉输入 |
| 3. EXTI配置 | `GPIO_EXTILineConfig(...)` | 选择哪一个端口的同编号引脚接入线路 |
| 3. EXTI配置 | `EXTI_Init(&EXTI_InitStructure)` | 设置线路、边沿、Interrupt模式并解除线路屏蔽 |
| 4. NVIC配置 | `NVIC_Init(&NVIC_InitStruct)` | 设置 IRQ 通道及优先级，允许CPU响应 |
| 配置中断函数 | 写与启动文件一致的 `...IRQHandler` | 进入后检查来源、处理数据、清除挂起位 |

### 时钟、输入模式与端口映射

原注释“EXTI不需要开启时钟”适用于这里的 F103 标准库流程，EXTI 没有类似 GPIOB 的独立 RCC 时钟使能项；**配置 AFIO_EXTICR 仍需先开启 AFIO 时钟**。上拉输入让未被外部电路拉低的输入具有默认高电平。输入模式里的 `GPIO_Speed_50MHz` 不决定采样或中断频率。映射与时钟要求已对照 F1 手册。[RM0008](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)

```c
GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource0);
GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);
```

`GPIO_PinSource0` 表示编号0，映射到 EXTI0。`GPIO_Pin_0` 是 GPIO 操作中的位掩码。这两个参数的用途不同，调用 `GPIO_EXTILineConfig()` 时按函数要求使用 `PinSource`。同一条 EXTI0 一次选择一个端口来源，PA0 与 PB0 会竞争同一条线路；本工程 PB0、PB1、PB14 分别使用三条线路。

### EXTI线路与 NVIC 通道的数量关系

`EXTI_Line0 | EXTI_Line1` 是位掩码，可以让两条线路获得相同边沿设置。`NVIC_IRQChannel` 存的是一个 IRQ 编号，需要给 EXTI0 和 EXTI1 分别调用 `NVIC_Init()`。

| GPIO编号 | NVIC通道 |
|---|---|
| 0～4 | EXTI0_IRQn～EXTI4_IRQn，各自独立 |
| 5～9 | 共同进入 EXTI9_5_IRQn |
| 10～15 | 共同进入 EXTI15_10_IRQn |

所以 PB14 应进入 `EXTI15_10_IRQHandler()`，PB0、PB1 则各有入口。多条线路共用一个入口时，要检查各自挂起位；如果配置了多条线，通常使用多个独立 `if` 分别处理。

原注释写了“上升沿或者下降沿都触发”，当前赋值却是 EXTI_Trigger_Falling，实际只检测下降沿。只有确实需要双边沿时，才采用 EXTI_Trigger_Rising_Falling 并重新设计计数判断，避免一个脉冲被重复累计。

原稿启动文件 startup_stm32f10x_md.s 已为这些 IRQ 配好向量并提供弱定义，应用源码使用完全一致的函数名后由链接器接到对应入口。主循环调用初始化函数一次，边沿到达后由硬件转入ISR，从中断返回后继续原先流程。

### NVIC 优先级与两路初始化

`NVIC_PriorityGroup_2` 在本机 F103 标准库中将4位优先级分成2位抢占优先级、2位子优先级，两类取值各为0～3。数值较小优先级更高；抢占优先级控制嵌套，子优先级参与同组多个待处理请求的选择。分组会影响整个 NVIC，本工程两个模块重复设置同一个分组，学习时可保留，集中到系统初始化更便于统一管理。[Arm NVIC 说明](https://arm-software.github.io/CMSIS_5/5.9.0/Core/html/group__NVIC__gr.html)

下面是对应两路初始化的连续教学片段。

```c
NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

NVIC_InitTypeDef NVIC_InitStruct = {
    .NVIC_IRQChannel = EXTI0_IRQn,
    .NVIC_IRQChannelCmd = ENABLE,
    .NVIC_IRQChannelPreemptionPriority = 1,
    .NVIC_IRQChannelSubPriority = 1
};
NVIC_Init(&NVIC_InitStruct);

NVIC_InitStruct.NVIC_IRQChannel = EXTI1_IRQn;
NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
NVIC_Init(&NVIC_InitStruct);
```

原稿里第二路先写子优先级2，随后又赋值1，实际传给 `NVIC_Init()` 的是1。赋值语句结尾残留的逗号在这里构成逗号表达式，当前版本可以编译，但逐条赋值采用分号更容易检查。这段教学片段保留1与2的原意。

## 4. 红外计数与中断函数

```text
PB14出现下降沿
    ↓
EXTI14产生挂起请求 → NVIC进入 EXTI15_10_IRQHandler
    ↓
EXTI_GetITStatus(EXTI_Line14) 检查来源
    ↓
CountNumber++ → EXTI_ClearITPendingBit(EXTI_Line14)
    ↓
退出中断，返回原先执行位置 → 主循环读取累计值并显示
```

`EXTI_GetITStatus()` 检查挂起标志及对应的中断屏蔽状态；处理后清除挂起标志，下一次跳变才能继续按预期处理。标准库的 `EXTI_ClearITPendingBit()` 向 PR 对应位写1完成清除，通常直接调用库函数。外设设置、状态检查与清除过程可对照归档的 `stm32f10x_exti.c`。

`InferSensor_Get()` 返回下降沿累计次数；`InferSensorGet()` 返回 PB14 此刻的0/1电平。两个函数名只差下划线和部分大小写，阅读与调用时尤其容易混淆。持续低电平只产生最初的下降沿，保持低电平期间不会在每次主循环里继续计数。

中断里保留短小的数据处理，OLED发送由主循环负责。长时间刷新显示或阻塞延时放入ISR，会增加其他中断的响应延迟；高速输入时挂起位也无法保存无限多个事件。

## 5. 旋转编码器怎样判断加减

两路增量式编码器信号存在相位先后。原稿把两路下降沿分别接入中断，再读取另一相的电平来决定是否计数。实际顺时针对应加一还是减一，还需观察接线与机械转向。[ST 定时器与编码器说明](https://www.st.com/resource/en/application_note/dm00042534-introduction-to-timers-for-stm32-mcus-stmicroelectronics.pdf)

![编码器两相的理想状态序列和当前计数规则](../assets/EXTI/encoder_quadrature_count.png)

[查看可缩放 SVG](../assets/EXTI/encoder_quadrature_count.svg)。这是按代码推导的理想序列，实际触点抖动与波形尚待测量。

| 发生的边沿 | 另一相电平 | 原稿动作 |
|---|---|---|
| PB0下降 | PB1为0 | `Encoder_Count--` |
| PB0下降 | PB1为1 | 保持计数 |
| PB1下降 | PB0为0 | `Encoder_Count++` |
| PB1下降 | PB0为1 | 保持计数 |

例如 `11→01→00→10→11` 中，第一次PB0下降时PB1为1，计数保持；随后PB1下降时PB0为0，累计加一。反向序列 `11→10→00→01→11` 累计减一。本实现对一个理想AB完整周期只计一次，后续若学习定时器编码器模式，还会遇到其他解码倍率。

### 本次读取增量再累加的含义

`EncoderSensor_Get()` 先取走 `Encoder_Count`，再将它清零，因此返回的是**自上次取走以来的净增减量**。主循环需要用 `Num += EncoderSensor_Get()` 累加到总量。若只写赋值，会反复用很小的区间增量覆盖累计值。

现在的 `Num` 表示本算法累计计数，换算整圈数或转速前，要先标定“当前算法下每圈实际产生多少计数” `C_rev`。

$$n=\frac{Num}{C_{rev}},\qquad RPM=\frac{\Delta Count}{C_{rev}\,\Delta t}\times60$$

其中 $\Delta t$ 以秒为单位。整数除法会截去小数，需要小数圈数时选择合适的浮点或定点表示。未确认编码器每圈脉冲、卡点与解码倍率前，保留 `C_rev` 待标定。

## 6. OLED显示与这次遇到的写法问题

| 当时的问题 | 原因与对应写法 |
|---|---|
| `OLED_ShowChar(1,1,"A")` 报类型错 | 第三个参数是一个 `char`，使用 `'A'`；字符串用 `OLED_ShowString()` |
| 调用 `InferSensorInit()` 提示未声明 | `main.c` 需要包含 `InferSensor.h`，当前版本已包含 |
| 定义 `uint16_t CountNumber` 后报错 | 变量声明末尾需要分号 |
| NVIC初始化第43行“int不是结构体” | 先前初始化列表中成员之间缺逗号，后续的点号被连到整数；两路NVIC配置也要分别提交 |
| 第二路子优先级设置重复 | 原稿的2被后面的1覆盖，应只保留计划采用的值 |
| 红外与编码器初始化函数重名 | 当前编码器函数已改为 `EncoderSensorInit()`，头文件声明与main调用一致 |
| 多处包含 `stdint.h` | `uint16_t/int16_t` 来自标准类型头，F1设备头也可间接引入；头文件自包含更方便独立复用，同一标准头有保护机制 |

第4行原稿调用 `OLED_ShowNum(4, 1, Num, 5)`，这个接口接受 `uint32_t`。如果 `Num=-1`，隐式转成32位无符号数后是4294967295，原函数会显示末5位 `67295`。计数需要正负方向时可采用下面的显示调用，正负号额外占一列。

```c
OLED_ShowSignedNum(4, 1, Num, 5);
```

当前 `Num` 和编码器区间计数都是 `int16_t`，范围为 $-32768\sim32767$，长时间运行要规划累计量范围；对射累计值 `uint16_t` 达到65535后继续增加会回到0。显示长度固定5位时，超长数值也会被截成末5位，应把数据范围与屏幕列数一起设计。

## 7. 中断与主循环共享变量

原稿的 `CountNumber` 和 `Encoder_Count` 同时被ISR和普通函数访问。教学改进可给它们加 `volatile`，要求编译器每次按内存读写；这不提供“读取后清零”两个步骤之间的互斥。

```text
主循环取到 Encoder_Count = 3
        ↓
刚好被中断打断，中断将它加到4
        ↓
主循环恢复，执行 Encoder_Count = 0
        ↓
本次返回3，新来的1次计数丢失
```

取值清零时可以使用短临界区，并恢复进入前的中断屏蔽状态。下面的代码用于讲清改进位置，尚未应用到原工程；它处理计数一致性，恒零现象仍需按第8节确认输入信号。

```c
static volatile int16_t Encoder_Count = 0;

int16_t EncoderSensor_Get(void)
{
    uint32_t oldMask = __get_PRIMASK();
    __disable_irq();
    int16_t delta = Encoder_Count;
    Encoder_Count = 0;
    __set_PRIMASK(oldMask);
    return delta;
}
```

临界区只包住取值和清零，OLED刷新放在外面。`__get_PRIMASK()` / `__set_PRIMASK()` 已核对当前工程的 CMSIS 编译器适配头；恢复旧值能兼顾调用前本来已经关闭可屏蔽中断的情形。[Arm 核心寄存器访问](https://arm-software.github.io/CMSIS_6/latest/Core/group__Core__Register__gr.html)

## 8. 第四行一直00000的现场排查

以下是 **2026-11-22 的后续只读检查**，与昨天写代码的过程分开标日期。没有用本次笔记整理去重新烧录或改写寄存器。

| 已核对的项目 | 实际记录 | 能支持的判断 |
|---|---|---|
| 芯片Flash | 读回5348字节，与当前AXF转出的二进制SHA256一致 | 芯片中存在这版程序 |
| PB0/PB1 | GPIOB CRL对应两脚为上拉输入 | 输入模式已写入 |
| AFIO EXTICR1 | `0x00000011` | EXTI0与EXTI1映射到PB0/PB1 |
| EXTI IMR与FTSR | 均为 `0x00004003` | EXTI0/1/14中断及下降沿配置已生效 |
| NVIC ISER0 | `0x000000C0` | EXTI0、EXTI1通道已使能 |
| CPU状态 | 未暂停 | 当时处于运行状态 |
| 旋转时12次低速采样 | PB0一次为0，其余1；PB1全为1；Num全0 | 抓到PB0低电平，PB1相位仍待确认 |

大约0.5秒一次的只读采样会漏掉短脉冲，这组记录不足以认定PB1一直没有跳变。也没有同步抓取两个引脚的完整波形，因此不能凭它确认接触不良、模块损坏或旋转方向。

> [!todo] 仍待执行结果的稳定电平测试
> 先断电并从PB0/PB1拔开编码器两路信号线。将主板PB0接主板GND，上电后，用跳线将PB1短接同一个GND一次再松开。已确认两脚是上拉输入，这个接法会让PB1产生下降沿，且中断判断时PB0为0，按代码应累计加一。
> 测试时保持模块两路输出与这两个引脚断开，避免把外部输出直接短接地。第四行是否增加仍待用户反馈。增加后可继续查编码器公共端、两相输出和插接；保持0时继续查引脚电平、IRQ响应和代码执行位置。

[Flash与寄存器检查记录](代码/2026-11-21_OLED红外与编码器/排错证据/verification.json) · [旋转时采样记录](代码/2026-11-21_OLED红外与编码器/排错证据/rotating-read.json)

## 9. 头文件、自动收录与跳转

本工程自己的 `Hardware` 在头文件搜索顺序最前，通用驱动直接引用 `D:/STM32/goat-hardware`。本地有同名OLED模块时，对应共享模块会被排除，防止两套函数接口混用。同步器负责工程文件名单、include路径与clangd数据库，调用函数仍需要相应 `#include`。

| 环节 | 需要满足的条件 |
|---|---|
| 找到声明 | 当前C文件包含相应H，拼写与大小写一致 |
| 找到实现 | 对应C进入Keil列表和clangd数据库 |
| VS Code跳转 | 当前工程数据库位置正确，语言服务已加载新配置 |
| 真正运行新版 | 编译生成新AXF/HEX，再下载到芯片 |

`.clangd` 已针对 `stdint.h` 关闭Include Cleaner提示；`.vscode/settings.json` 中的 `editor.hover.enabled=onKeyboardModifier` 使原生浮窗改为按Ctrl悬停，行尾Error Lens继续提示。提示显示方式与程序的真实语法、硬件电平分别核对。

## 10. 完整应用原稿

[全部原稿目录](代码/2026-11-21_OLED红外与编码器/原稿/) · [共享驱动快照](代码/2026-11-21_OLED红外与编码器/共享驱动快照/) · [SHA-256源码清单](代码/2026-11-21_OLED红外与编码器/源码清单.json)

原稿及依赖共102个文件，包括标准库、启动文件、CMSIS头、共享C/H、构建脚本与配置；字体转换工具、可执行文件、旧构建产物和缓存未纳入。原稿的工具路径保持捕获时内容。复现归档构建时，将原稿与共享快照复制到英文工作路径，再在复制件的 `sharedLibrary` 中指定快照位置；这次构建用的配置调整仅发生于临时副本。

以下六个应用文件全文嵌入，保留原注释；实际OLED驱动实现与字模可从原稿目录查阅。

### user/main.c

[查看字节原稿](%E4%BB%A3%E7%A0%81/2026-11-21_OLED%E7%BA%A2%E5%A4%96%E4%B8%8E%E7%BC%96%E7%A0%81%E5%99%A8/%E5%8E%9F%E7%A8%BF/user/main.c)

```c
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
```

### Hardware/InferSensor.h

[查看字节原稿](%E4%BB%A3%E7%A0%81/2026-11-21_OLED%E7%BA%A2%E5%A4%96%E4%B8%8E%E7%BC%96%E7%A0%81%E5%99%A8/%E5%8E%9F%E7%A8%BF/Hardware/InferSensor.h)

```c
#ifndef __INFER_SENSOR_H
#define __INFER_SENSOR_H

#include "stdint.h"
void InferSensorInit(void);
uint8_t InferSensorGet(void);
void InferSensorInit(void);
uint16_t InferSensor_Get(void);


#endif
```

### Hardware/InferSensor.c

[查看字节原稿](%E4%BB%A3%E7%A0%81/2026-11-21_OLED%E7%BA%A2%E5%A4%96%E4%B8%8E%E7%BC%96%E7%A0%81%E5%99%A8/%E5%8E%9F%E7%A8%BF/Hardware/InferSensor.c)

```c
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
```

### Hardware/Encoder.h

[查看字节原稿](%E4%BB%A3%E7%A0%81/2026-11-21_OLED%E7%BA%A2%E5%A4%96%E4%B8%8E%E7%BC%96%E7%A0%81%E5%99%A8/%E5%8E%9F%E7%A8%BF/Hardware/Encoder.h)

```c
#ifndef __ENCODER_H
#define __ENCODER_H

#include <stdint.h>

void EncoderSensorInit(void);
void EXTI0_IRQHandler(void);
void EXTI1_IRQHandler(void);
int16_t EncoderSensor_Get(void);

#endif
```

### Hardware/Encoder.c

[查看字节原稿](%E4%BB%A3%E7%A0%81/2026-11-21_OLED%E7%BA%A2%E5%A4%96%E4%B8%8E%E7%BC%96%E7%A0%81%E5%99%A8/%E5%8E%9F%E7%A8%BF/Hardware/Encoder.c)

```c
#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include <stdint.h>

int16_t Encoder_Count = 0;

void EncoderSensorInit(void) {
    //1.这里要配置中断的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
    //exti不需要开启时钟
    

    //2.配置GPIOB
    GPIO_InitTypeDef GPIO_InitStructure = {
        .GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_0,
        .GPIO_Speed = GPIO_Speed_50MHz,
        .GPIO_Mode = GPIO_Mode_IPU
    };
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    //3.EXTI的配置
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource0);
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);

    EXTI_InitTypeDef EXTI_InitStructure = {
        .EXTI_Line = EXTI_Line0 | EXTI_Line1,//选择中断线路
        .EXTI_LineCmd = ENABLE,//开启中断
        .EXTI_Mode = EXTI_Mode_Interrupt,//开启中断
        .EXTI_Trigger = EXTI_Trigger_Falling//选择上升沿或者下降沿都触发
    };
    EXTI_Init(&EXTI_InitStructure);
    
    //4.配置NVIC
        NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

        NVIC_InitTypeDef NVIC_InitStruct = {
            .NVIC_IRQChannel = EXTI0_IRQn, // 10 - 15号都在10内
            .NVIC_IRQChannelCmd = ENABLE,
            .NVIC_IRQChannelPreemptionPriority = 1,
            .NVIC_IRQChannelSubPriority = 1,
        }; 
        NVIC_Init(&NVIC_InitStruct);



        NVIC_InitStruct.NVIC_IRQChannel = EXTI1_IRQn;
        NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE,
        NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
        NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1,
        NVIC_Init(&NVIC_InitStruct);
}

int16_t EncoderSensor_Get(void) {
    int16_t temp;
    temp = Encoder_Count;
    Encoder_Count = 0;
    return temp;
}
//配置中断函数
void EXTI0_IRQHandler(void) { //命名源来自于启动文件
    if(EXTI_GetITStatus(EXTI_Line0) == SET) {

        if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == 0) {
            Encoder_Count --;
        }
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
} 

void EXTI1_IRQHandler(void) { //命名源来自于启动文件
    if(EXTI_GetITStatus(EXTI_Line1) == SET) {

       if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_0) == 0) {
            Encoder_Count ++;
        }
        EXTI_ClearITPendingBit(EXTI_Line1);
    }
}
```

### Hardware/OLED.h

[查看字节原稿](%E4%BB%A3%E7%A0%81/2026-11-21_OLED%E7%BA%A2%E5%A4%96%E4%B8%8E%E7%BC%96%E7%A0%81%E5%99%A8/%E5%8E%9F%E7%A8%BF/Hardware/OLED.h)

```c
#ifndef __OLED_H
#define __OLED_H
#include "stdint.h"

void OLED_Init(void);
void OLED_Clear(void);
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowSignedNum(uint8_t Line, uint8_t Column, int32_t Number, uint8_t Length);
void OLED_ShowHexNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);
void OLED_ShowBinNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
```

## 11. 复习时自己检查

1. PB14、PB0、PB1各进入哪个中断函数？为什么PB14需要再检查具体线路？
2. 若把PB0换成PA0，哪些GPIO时钟和AFIO映射需要变化？
3. 能否把 `EXTI0_IRQn | EXTI1_IRQn` 赋给一个 `NVIC_IRQChannel`？
4. 按 `11→01→00→10→11` 手推每一步，哪一步真正让计数增加？
5. `InferSensor_Get()`、`InferSensorGet()`、`EncoderSensor_Get()`各返回什么？
6. 当Num=-1时，原来的无符号显示函数为什么会显示67295？
7. 为什么给变量加volatile以后，取值和清零仍可能丢一次中断？
8. 12次PB1采样均为1，能否证明它没有短脉冲？需要什么后续证据？

> [!summary] 本次保留的三个要点
> - 外部中断要把GPIO、AFIO、EXTI、NVIC和中断入口连通，处理后清除对应挂起位。
> - 编码器方向来自两相信号的时序关系，累计计数换算圈数还需要每圈计数值。
> - OLED接口、计数符号与ISR共享数据要配合设计；编译与寄存器配置通过后，仍需核对实物输入。
