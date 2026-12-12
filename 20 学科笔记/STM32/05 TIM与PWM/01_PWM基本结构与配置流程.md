---
tags: [STM32, TIM, PWM, 标准库]
类型: 课程截图学习笔记
创建: 2026-11-25
更新: 2026-11-25
状态: 已整理，待自测与实板验证
---

# PWM 基本结构与配置流程

[返回 STM32 学习入口](../README.md) · [GPIO 的八种工作模式](../01%20GPIO/01_GPIO的八种工作模式.md)

> [!abstract] 先记住一条主线
> **开时钟 → 配 GPIO 复用输出 → 选定时器时钟 → 配时基 → 配输出比较 → 启动定时器。**
> `PSC` 决定数得多快，`ARR` 决定数到哪里重来，`CCR` 决定一个周期内有效多久。

> [!info] 本篇适用范围
> 依据用户提供的“PWM基本结构”课程截图整理。截图展示基本结构与波形，下面的完整配置步骤、参数计算和代码是教学补充，不是截图中可见的原代码。
> 示例采用 **STM32F103C8T6、标准外设库、TIM2_CH1 → PA0 默认映射、向上计数、边沿对齐、PWM 模式 1、高有效**。时钟计算假设 TIM2 输入时钟为 72 MHz；换芯片、引脚、时钟或计数方式后应重新核对。课程原截图不归档。

## 1. 把截图中的结构串起来

![PWM时基、输出比较与配置流程重绘](../assets/PWM/pwm_structure_flow.png)

[查看 SVG 原图](../assets/PWM/pwm_structure_flow.svg)。暗色概念重绘，不是示波器实测图。

```text
定时器输入时钟 CK_INT
        ↓
     PSC 预分频
        ↓
     CNT 递增计数 ← ARR 规定周期上限
        ↓ 与 CCRx 比较
     OCxREF 内部参考信号
        ↓ 输出极性、通道输出使能
     TIMx_CHx → GPIO 复用输出 → 引脚
```

| 部分 | 含义 | 直觉理解 |
|---|---|---|
| PSC | Prescaler，预分频器 | 每收到 `PSC+1` 个输入时钟，CNT 加 1 |
| CNT | Counter，计数器 | 当前数到几；本例从 0 数到 ARR，再回到 0 |
| ARR | Auto-reload register，自动重装载寄存器 | 一个周期有 `ARR+1` 个计数节拍；向上计数溢出后 CNT 回 0，不是装入 ARR |
| CCRx | Capture/Compare register，捕获/比较寄存器 | 本篇在输出比较模式使用，保存第 x 通道的比较阈值 |
| OCxREF | 输出比较内部参考信号 | CNT 与 CCRx 比较后产生的内部有效/无效状态 |
| 极性与输出使能 | 决定如何输出参考信号 | 有效状态对应高还是低，以及通道是否输出 |
| GPIO 复用输出 | 把定时器信号引到引脚 | 由外设控制引脚，不能随意选一个 GPIO 输出 PWM |

**时基单元管周期，输出比较单元管脉宽。** 对本例 TIM2 来说，4 个通道共用 PSC、CNT、ARR，各有 CCR1～CCR4。因此普通 PWM 配置下，它们频率相同，占空比可以分别设置；截图“输出比较单元×4”不表示存在 4 套独立时基。

## 2. 图中的 ARR=99、CCR=30 怎么得到波形

在本篇“向上计数 + PWM 模式 1”的条件下：

$$
OCxREF=\begin{cases}
\text{有效},&CNT<CCRx\\
\text{无效},&CNT\ge CCRx
\end{cases}
$$

当极性设为 `TIM_OCPolarity_High` 时，有效对应引脚高电平，无效对应低电平。

```text
CNT： 0  1  2  …  29 | 30  31  …  99 | 0  1  …
输出：高 高 高 …  高 | 低  低  …  低 | 高 高 …
      ← 30 个节拍 →  ← 70 个节拍 →
      ←────── 一个周期共 100 个节拍 ──────→
```

`CNT=30` 时已经属于低电平一段。高电平覆盖 0～29，共 30 个节拍；完整周期覆盖 0～99，共 100 个节拍，所以占空比是 **30/100=30%**，不是 30/99，也不把 CCR 再加 1。

![ARR为99且CCR为30时的计数与PWM对应关系](../assets/PWM/pwm_counter_waveform.png)

[查看 SVG 原图](../assets/PWM/pwm_counter_waveform.svg)。CNT 实际按节拍离散变化，图中蓝色斜线为便于阅读的计数趋势示意。

> [!warning] 有效电平不总是高电平
> `TIM_OCPolarity_Low` 会反转本例的引脚电平，有效区仍占 30%，但高电平占 70%。PWM 模式 2 的有效/无效关系也与模式 1 相反。低有效 LED 的点亮比例还取决于接法，不要把“CCR 越大”和“灯一定越亮”直接画等号。

## 3. PWM 参数计算

以下公式限于本篇的向上计数、边沿对齐配置。令定时器输入时钟为 $f_{TIM}$：

$$
f_{CNT}=\frac{f_{TIM}}{PSC+1}
$$

$$
f_{PWM}=\frac{f_{TIM}}{(PSC+1)(ARR+1)},\qquad
T_{PWM}=\frac{(PSC+1)(ARR+1)}{f_{TIM}}
$$

在 PWM 模式 1、高有效、$0\le CCR\le ARR+1$ 且 CCR 值可写入寄存器时：

$$
D=\frac{CCR}{ARR+1},\qquad
t_H=\frac{CCR}{f_{CNT}}
$$

| 目标 | 写入的值 | 注意 |
|---|---|---|
| 输入时钟每 720 次，CNT 加 1 | `PSC=720-1` | PSC 写分频倍数减 1 |
| 一周期 100 个计数节拍 | `ARR=100-1` | 包含 CNT=0 这一拍 |
| 30% 占空比 | `CCR=30` | CCR 是高电平节拍数，不减 1 |

若 $f_{TIM}=72\text{ MHz}$，选择 `PSC=719、ARR=99、CCR=30`：

$$
f_{CNT}=100\text{ kHz},\quad t_{tick}=10\,\mu s
$$

$$
f_{PWM}=1\text{ kHz},\quad T_{PWM}=1\text{ ms},\quad
t_H=300\,\mu s,\quad D=30\%
$$

固定 PSC、ARR 后，`CCR=0/30/50/100` 分别对应 `0%/30%/50%/100%`。其中 `CCR=100` 大于 ARR=99，CNT 始终小于 CCR，所以持续有效；`CCR=99` 只有 99%。

> [!note] 两个容易混淆的边界
> - F103 的 TIM2 是 16 位定时器。若 `ARR=65535`，`ARR+1=65536` 无法写入 16 位 CCR，不能直接用该值获得 100%；本例 ARR=99 没有这个问题。
> - 增大 ARR 可以细分占空比，但会影响频率。PSC 不变时，ARR 越大，频率越低；占空比的最小步长为 `1/(ARR+1)`。

### 72 MHz 是怎么来的

TIM2 在 APB1 上。STM32F103 的定时器时钟规则是：**APB 预分频为 1 时，定时器时钟等于 PCLK；APB 预分频不为 1 时，定时器时钟等于 2×PCLK。**

常见时钟树为 `HCLK=72 MHz → APB1分频2 → PCLK1=36 MHz → TIM2时钟=72 MHz`。这只是常见配置，不能看到 F103 就默认所有工程的 TIM2 都是 72 MHz。本篇示例不配置系统时钟，使用前需核对工程的 `SystemInit()` 与 RCC 配置。

## 4. 配置流程：每一步配什么、对应哪段硬件

| 步骤 | 要配置的内容 | 标准库调用 | 对应截图 |
|---|---|---|---|
| ① 开时钟 | TIM2 在 APB1，GPIOA 在 APB2 | `RCC_APB1PeriphClockCmd()`、`RCC_APB2PeriphClockCmd()` | 让定时器、引脚相关外设可以工作 |
| ② 配 GPIO | PA0，复用推挽输出 | `GPIO_Init()`、`GPIO_Mode_AF_PP` | 最右侧 GPIO |
| ③ 选时钟源 | 以内部时钟驱动 TIM2 | `TIM_InternalClockConfig(TIM2)` | PSC 前面的输入箭头 |
| ④ 配时基 | PSC、ARR、向上计数 | `TIM_TimeBaseInit()` | PSC、CNT、ARR |
| ⑤ 配输出比较 | PWM1、CCR1、高有效、通道输出使能 | `TIM_OC1Init()` | 比较器、REF、极性选择及输出使能 |
| ⑥ 装载参数并启动 | 预装载、更新事件、启动 CNT | `TIM_OC1PreloadConfig()`、`TIM_ARRPreloadConfig()`、`TIM_GenerateEvent()`、`TIM_Cmd()` | 参数更新与运行控制 |

②和③之间没有必须遵守的先后依赖；学习时按表记忆即可。核心是 **先开时钟、完成配置，最后启动计数**。

### 为什么 GPIO 要设成复用推挽

普通推挽输出由 GPIO 的输出寄存器控制；复用推挽输出让 TIM2 的通道信号控制 PA0。F103 不使用后续部分系列的 `GPIO_PinAFConfig()` 逐脚选 AF；需要改映射时通过 AFIO 重映射配置。

本例使用默认 `TIM2_CH1 → PA0`，不调用重映射函数，也不要求为默认映射额外开启 AFIO。若改用重映射，才需要核对 AFIO 时钟、重映射位及对应引脚。默认映射可查 [STM32F103x8/xB 数据手册的引脚定义](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf)。

`GPIO_Speed_50MHz` 是 GPIO 输出速度等级，**不是 PWM 频率，也不是给定时器设置 50 MHz 时钟**。

### 输出使能和启动计数是两回事

- `TIM_OutputState_Enable`：使能通道 1 的输出，对应 CC1E。
- `TIM_Cmd(TIM2, ENABLE)`：使能计数器，对应 CEN。
- 若换成 F103C8 的高级定时器 TIM1，还需要 `TIM_CtrlPWMOutputs(TIM1, ENABLE)` 打开主输出 MOE，并核对 TIM1 的时钟与引脚。TIM2 不需要这一项。

**硬件自动产生 PWM 不需要 NVIC 或定时器中断。** 中断只在需要定时执行额外软件操作时再配。

## 5. 一份连续的标准库教学示例

下面是一份完整 `main.c` 教学代码，依赖工程现有 CMSIS、标准外设库、启动文件及系统时钟配置。假设上电初始化后的 TIM2 尚未被其他模块占用，且 TIM2 时钟为 72 MHz。

```c
#include "stm32f10x.h"

static void PWM_Init(void)
{
    GPIO_InitTypeDef gpio;
    TIM_TimeBaseInitTypeDef timeBase;
    TIM_OCInitTypeDef outputCompare;

    /* 1. 开启外设时钟：TIM2 属于 APB1，GPIOA 属于 APB2 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    /* 2. 默认映射：TIM2_CH1 从 PA0 输出 */
    GPIO_StructInit(&gpio);
    gpio.GPIO_Pin = GPIO_Pin_0;
    gpio.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);

    /* 3. 选择内部时钟 */
    TIM_InternalClockConfig(TIM2);

    /* 4. 72 MHz / 720 / 100 = 1 kHz */
    TIM_TimeBaseStructInit(&timeBase);
    timeBase.TIM_Prescaler = 720 - 1;
    timeBase.TIM_Period = 100 - 1;
    timeBase.TIM_CounterMode = TIM_CounterMode_Up;
    timeBase.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(TIM2, &timeBase);

    /* 5. PWM 模式 1、高有效，初始占空比 30% */
    TIM_OCStructInit(&outputCompare);
    outputCompare.TIM_OCMode = TIM_OCMode_PWM1;
    outputCompare.TIM_OutputState = TIM_OutputState_Enable;
    outputCompare.TIM_OCPolarity = TIM_OCPolarity_High;
    outputCompare.TIM_Pulse = 30;
    TIM_OC1Init(TIM2, &outputCompare);

    /* 6. 参数在更新事件生效；装载初值后启动计数 */
    TIM_OC1PreloadConfig(TIM2, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM2, ENABLE);
    TIM_GenerateEvent(TIM2, TIM_EventSource_Update);
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);
    TIM_Cmd(TIM2, ENABLE);
}

int main(void)
{
    PWM_Init();

    while (1)
    {
        /* PWM 由硬件持续产生，不需要在这里手动翻转 GPIO */
    }
}
```

代码中的 `TIM_Pulse` 写入 **CCR1**，不是脉冲个数；`TIM_Period` 写入 ARR，单位是计数值，不是毫秒。

`TIM_ClockDivision` 设置 CKD，主要关系到数字滤波/死区使用的采样时钟，**不是 CNT 计数时钟的 PSC 预分频**，不能再把它乘进上面的 PWM 频率公式。

### 改变占空比

初始化以后，可在需要的位置选择调用：

```c
TIM_SetCompare1(TIM2, 0);    // 0%，持续低电平
TIM_SetCompare1(TIM2, 30);   // 30%
TIM_SetCompare1(TIM2, 50);   // 50%
TIM_SetCompare1(TIM2, 100);  // 100%，持续高电平
```

这四行是不同取值的示例；连续执行不会逐段保持这些比例，最终只保留最后写入的值。占空比要变化多久，应由程序的实际更新时机决定。

本例已开启 CCR1 预装载：运行中 `TIM_SetCompare1()` 写入新值，通常在下一个更新事件生效，避免在周期中间突然改变比较阈值。ARR 预装载同理；PSC 本身也需要更新事件装载。初始化时主动产生一次更新事件，让参数在启动前就绪；不需要为了改 CCR 每次都重做初始化。

## 6. 常见问题速查

| 现象或误解 | 优先核对 |
|---|---|
| CNT 在走，引脚没有波形 | GPIO 是否复用推挽、是否是对应 CH 引脚、CCxE 是否打开；TIM1 还要核对 MOE |
| 波形频率与公式差一倍 | 是否把 PCLK1 当成 TIM2 输入时钟，漏了 APB 分频后的定时器倍频规则 |
| ARR=99、CCR=30，却算成 30/99 | 一个周期包含 0～99，共 100 个节拍 |
| 写 `TIM_Pulse=30-1` | CCR 不像 PSC/ARR 那样统一减 1；本例写 30 才是 30% |
| 改了 CCR，某一周期后才生效 | 已开启预装载时属于正常行为 |
| 用软件反复写 GPIO 才出现变化 | 硬件 PWM 应由 TIM 输出，先检查模式、映射及启动配置 |
| 同一 TIM 的几个 PWM 通道改频率互相影响 | 共用时基；修改 PSC/ARR 会影响所有普通 PWM 通道 |

## 7. 自测与验证边界

1. `ARR=99、CCR=30` 时，CNT=29 和 CNT=30 分别输出什么？为什么高电平不是 31 拍？
2. TIM2 时钟 72 MHz、`PSC=71、ARR=999、CCR=250`，频率、占空比和高电平时间分别是多少？
3. 为什么 GPIO 配成普通推挽、只打开 CEN，仍不能保证 PWM 出现在引脚上？

> [!success]- 参考答案
> 1. 本篇配置下分别为高、低；高电平是 CNT=0～29，共 30 拍。
> 2. CNT 时钟 1 MHz，PWM 1 kHz、25%，高电平 250 μs。
> 3. 还需正确的引脚映射、GPIO 复用输出及通道输出使能；高级定时器还需 MOE。

整理、公式核对及教学代码编译不等于实板已经输出成功。实际验证时，应在确认时钟和映射后，用示波器或逻辑分析仪观察对应引脚与 GND，核对周期和高电平时间；0%/100% 是恒定电平，不会有周期边沿。用户独立自测、烧录和实测结果待补充。

### 本次整理验证（2026-11-25）

- 从正文提取完整教学 `main.c`，使用本机 Keil Arm Compiler 6 和 OLED 工程实际头文件/宏配置，采用编译器支持的 Arm 目标参数，附加 `-Wall -Wextra -Werror` 编译为目标文件通过；未链接完整固件。
- 核对 1 kHz / 30% / 300 μs 示例、自测参数及 CCR=0/30/50/99/100 的计数边界；两张 SVG 解析、PNG 尺寸与目视排版、本篇及索引共 26 个本地链接检查通过。
- 只读参考工程的 `main.c`、TIM 库 C/H 及 Keil 工程文件在验证前后哈希一致；未改工程、未烧录，未测试原生 Obsidian 与手机渲染。
- 验证记录：`D:/Obsidian/tmp/pwm-notes-20261125/verification.json`。

## 资料与核对依据

- 用户提供的“PWM基本结构”截图：PSC、CNT、ARR、CCR、有效电平比较关系与示意波形；未从被截断的底部猜测完整课程步骤。
- [ST RM0008 参考手册](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)：RCC 定时器时钟、TIM2～TIM5 的 PWM mode 与 CCMR/CCER/CR1 寄存器资料入口；网页读取受文件大小限制，不声称本轮逐页核读全文。
- [ST STM32F103x8/xB 数据手册](https://www.st.com/resource/en/datasheet/stm32f103c8.pdf)：器件定时器类型、引脚和复用功能。
- 本机标准库 `D:/STM32/STM32_Workspace/OLED/std_periph_driver/src/stm32f10x_tim.c` 及对应头文件：核对 `TIM_TimeBaseInit`、`TIM_OCStructInit`、`TIM_OC1Init`、`TIM_SetCompare1` 和更新事件接口。此目录仅作只读参考，未修改原工程。
