---
tags: [学科笔记, C语言, 练习]
cssclasses: [cpp-learning-note]
日期: 2026-10-01
类型: 练习
源文件: D:\Clang\B1.c
---

# 10月1日的练习（printf 与转义字符）

> 课程：C 语言恢复训练 · 第 1 课  
> 今日主题：**程序基本结构 / `printf` / 双引号、反斜杠与换行的转义**

## 🗺️ 今日知识地图

- [[#一、C 程序的基本结构]]
- [[#二、printf 输出固定文本]]
- [[#三、转义字符]]
- [[#四、程序运行过程]]
- [[#五、我的课程原始代码]]
- [[#六、整理后的标准版本]]
- [[#七、今日结论]]

---

## 一、C 程序的基本结构

| 代码 | 作用 |
|---|---|
| `#include <stdio.h>` | 引入标准输入输出函数声明 |
| `int main(void)` | 程序入口 |
| `{ ... }` | 函数体，程序的实际执行区域 |
| `return 0;` | 程序正常结束 |

```c
#include <stdio.h>

int main(void) {
    return 0;
}
```

> [!note] 与 C++ 对照
> C++ 常用 `#include <iostream>` 和 `cout`；C 语言当前使用 `#include <stdio.h>` 和 `printf`。

## 二、`printf` 输出固定文本

```c
printf("His favorite song is \"Lemon Tree\"\n");
```

- `printf`：把内容输出到控制台。
- 双引号中的内容：字符串字面量。
- 语句末尾的 `;`：表示这一条语句结束。

## 三、转义字符

### 速查表

| 源码写法 | 实际效果 | 本题用途 |
|---|---|---|
| `\"` | 输出一个双引号 | 包住歌曲名 `"Lemon Tree"` |
| `\\` | 输出一个反斜杠 | 输出 Windows 路径 |
| `\n` | 换行 | 让第二次输出另起一行 |

### 为什么需要转义

字符串本身使用双引号包围：

```c
"一段字符串"
```

如果字符串内容也需要出现双引号，就必须写成 `\"`，否则编译器会误以为字符串已经结束。

同理，反斜杠本身负责引出转义序列，因此想显示一个真正的 `\`，源码中要写 `\\`。

> [!tip] 记忆口诀
> 想显示引号，在前面加反斜杠；想显示反斜杠，就写两个反斜杠。

## 四、程序运行过程

```text
进入 main
   ↓
第一次 printf
   ↓
输出歌曲名，并由 \n 换行
   ↓
第二次 printf
   ↓
输出 Windows 路径
   ↓
return 0，程序结束
```

实际输出：

```text
His favorite song is "Lemon Tree"
C:\Users\Example
```

## 五、我的课程原始代码

> [!example]- 展开查看 `D:\Clang\B1.c` 原始代码
> ```c
> // #include <stdio.h>
> // int main () {
> //     printf("Zhou lei is\" Gay\""); //转义符号 反斜杠
> //     return 0;
>     
>     
>
> // /*     常见的转移符号：
> //     \n 换行
> //     \\ 表示纯粹的\ */
> // }
>
> #include <stdio.h>
> int main () {
>     printf("His favorite song is \"Lemon Tree\"\n");
>     printf("C:\\Users\\Example");
>     return 0;
> }
> ```

原始文件中的前半部分已经整体注释，不参与运行；真正执行的是后面的 `main` 函数。

## 六、整理后的标准版本

下面只整理格式，并在最后一行补一个换行；原始文件与归档副本均未被改写。

```c
#include <stdio.h>

int main(void) {
    printf("His favorite song is \"Lemon Tree\"\n");
    printf("C:\\Users\\Example\n");
    return 0;
}
```

### 本次验证

- 编译标准：C11
- 编译选项：`-Wall -Wextra -pedantic`
- 编译结果：通过，无警告
- 运行结果：正确
- 退出码：`0`

## 七、今日结论

1. C 语言控制台输出使用 `printf`，需要包含 `<stdio.h>`。
2. 字符串内部的双引号写成 `\"`，反斜杠写成 `\\`。
3. `\n` 不会显示字母，而会让后续内容从下一行开始。

