---
tags: [学科笔记, Cpp, 字符串, 字符数组, cstring]
cssclasses: [cpp-learning-note]
日期: 2026-10-08
来源代码: D:\CPPs\str.cpp
状态: 已整理，需继续练习字符数组容量与函数返回值
---

# 字符数组与C风格字符串

> [!note]
> 本节学习的是 **C 风格字符串**：它本质上是一个以 `\0` 结尾的 `char` 数组。`strlen`、`strcpy`、`strcat` 等函数都依赖这个终止字符判断字符串在哪里结束。

## 一、这次整理的修改点

1. `char str[]` 在同一作用域声明了两次，而且第一种 `{ 'a','b','c','d' }` 没有 `\0`；应给两个例子使用不同变量名，并明确只有后者是合法 C 字符串。
2. `strcpy(a,b)`、`strcat(a,b)` 中的 `a`、`b` 尚未定义；目标数组还必须有足够容量，不能只看当前字符串长度。
3. `strcpy` 和 `strcat` 都会复制源字符串末尾的 `\0`；`strstr` 返回位置指针或 `nullptr`，不是直接返回“包含 / 不包含”。

## 二、整体思路

C 风格字符串可以记成：

$$
\text{字符串}=\text{若干普通字符}+\text{结尾的 }\backslash 0
$$

函数从数组开头向后读取，遇到第一个 `\0` 就认为字符串结束。因此必须同时考虑两件事：

- **内容是否有终点**：数组中必须存在 `\0`；
- **目标空间是否够大**：复制或拼接后，还要多留一个位置保存新的 `\0`。

| 写法 | 数组元素 | 是合法 C 字符串吗 | 原因 |
|---|---|---|---|
| `char chars[] = {'a','b','c','d'};` | 4 个 | 否 | 没有终止字符 `\0` |
| `char str[] = "abcd";` | 5 个 | 是 | 编译器自动补上 `\0` |

> [!warning]
> `cin >> str` 和 `scanf("%s", str)` 都按“字符串”处理，也都会在末尾写入 `\0`。数组容量不足时会越界；它们还会在空白字符处停止。需要读取带空格的一整行时，用 `cin.getline(str, sizeof(str))`。

## 三、内存白板图：`\0` 与 `strcat`

![[assets/C风格字符串内存图.svg]]

### 一次数据演示

设：

```cpp
char a[8] = "ab";
char b[] = "ABC";
```

执行 `strcat(a, b)` 时：

1. 先在 `a` 中找到原来的第一个 `\0`，位置是下标 `2`；
2. 从该位置开始复制 `b` 的 `A、B、C、\0`；
3. `a` 最终保存 `a b A B C \0`，也就是字符串 `"abABC"`。

目标数组所需的最小容量为：

$$
\operatorname{strlen}(a)+\operatorname{strlen}(b)+1
$$

这里是 $2+3+1=6$，而 `a` 有 8 个位置，所以容量足够。

## 四、图 2 函数速查

### 1. `<cstring>`：处理 C 字符串

| 函数 | 常用写法 | 作用与返回值 | 关键注意 |
|---|---|---|---|
| `strlen` | `size_t len = std::strlen(str);` | 返回 `\0` 前的字符数 | 不计算结尾的 `\0`；数组必须有终止字符 |
| `strcpy` | `std::strcpy(dst, src);` | 把 `src`（包括 `\0`）复制到 `dst`，返回 `dst` | `dst` 必须足够大 |
| `strcat` | `std::strcat(dst, src);` | 把 `src`（包括 `\0`）接到 `dst` 末尾，返回 `dst` | `dst` 原本必须有 `\0`，总容量必须足够 |
| `strcmp` | `int order = std::strcmp(a, b);` | 按字典序比较；负数 / 0 / 正数分别表示 `<` / `==` / `>` | 只判断正负，不要假设结果一定是 `-1` 或 `1` |
| `strstr` | `const char* p = std::strstr(a, b);` | 返回 `b` 在 `a` 中第一次出现的位置 | 没找到返回 `nullptr` |
| `strtok` | `std::strtok(str, delimiters);` | 按分隔符切出一个个片段 | 会修改原数组；后续调用传 `nullptr` |

`strstr` 可以这样理解：

```cpp
const char* found = std::strstr("hello world", "world");

if (found != nullptr) {
    // 找到了；found 指向原字符串中字母 w 所在的位置
}
```

### 2. `<cstring>`：直接处理内存字节

| 函数 | 常用写法 | 作用 | 关键注意 |
|---|---|---|---|
| `memset` | `std::memset(arr, 0, sizeof(arr));` | 把一段内存中的每个字节设为同一个值 | 它填的是“字节”，给整型数组清零最常用 |
| `memcpy` | `std::memcpy(dst, src, sizeof(src));` | 把指定数量的字节从 `src` 复制到 `dst` | 顺序是目标、源、字节数；两块区域不能重叠 |

> [!warning] `memset` 不是“给每个整数赋任意值”
> `memset(arr, 1, sizeof(arr))` 是把每个字节都写成 `1`，对 `int` 数组通常不会得到每项都是整数 `1`。初学阶段主要用它把数组清零。

### 3. `<cstdlib>`：把字符串转换成数值

| 函数 | 常用写法 | 转换结果 |
|---|---|---|
| `atoi` | `int value = std::atoi(str);` | C 字符串转 `int` |
| `atoll` | `long long value = std::atoll(str);` | C 字符串转 `long long` |
| `atof` | `double value = std::atof(str);` | C 字符串转 `double` |

这些旧函数不方便判断转换失败。在现代 C++ 中，如果数据来自 `std::string`，通常优先考虑 `std::stoi`、`std::stoll`、`std::stod`。

## 五、整理后的完整代码

对应可运行源码：[[str_checked.cpp]]

```cpp
#include <cstdlib>
#include <cstring>
#include <iostream>

int main() {
    // 预留足够容量；width 限制本次输入最多写入 99 个普通字符
    char input[100]{};
    std::cout << "请输入一个不含空格的字符串：";
    std::cin.width(sizeof(input));
    std::cin >> input;

    std::size_t len = std::strlen(input);
    std::cout << "字符串长度：" << len << '\n';

    char source[] = "ABC";

    // strcpy 会把 source 的终止字符 \0 一起复制过去
    char copied[20]{};
    std::strcpy(copied, source);
    std::cout << "复制结果：" << copied << '\n';

    // joined 必须为拼接后的全部字符和 \0 留出空间
    char joined[20] = "ab";
    std::strcat(joined, source);
    std::cout << "拼接结果：" << joined << '\n';

    int order = std::strcmp("apple", "banana");
    if (order < 0) {
        std::cout << "apple 的字典序更小\n";
    } else if (order == 0) {
        std::cout << "两个字符串相同\n";
    } else {
        std::cout << "apple 的字典序更大\n";
    }

    const char* found = std::strstr(joined, "ABC");
    if (found != nullptr) {
        std::cout << "ABC 第一次出现的下标：" << found - joined << '\n';
    }

    // strtok 会把分隔位置改写成 \0，因此必须使用可修改的字符数组
    char colors[] = "red,green,blue";
    for (char* token = std::strtok(colors, ",");
         token != nullptr;
         token = std::strtok(nullptr, ",")) {
        std::cout << "片段：" << token << '\n';
    }

    int numbers[3]{};
    std::memset(numbers, 0, sizeof(numbers));

    int sourceNumbers[3] = {10, 20, 30};
    int copiedNumbers[3]{};
    std::memcpy(copiedNumbers, sourceNumbers, sizeof(sourceNumbers));

    char integerText[] = "123";
    char longLongText[] = "1234567890123";
    char doubleText[] = "3.14";

    int integerValue = std::atoi(integerText);
    long long longLongValue = std::atoll(longLongText);
    double doubleValue = std::atof(doubleText);

    std::cout << integerValue << ' '
              << longLongValue << ' '
              << doubleValue << '\n';

    return 0;
}
```

## 六、原笔记中需要改正的表述

| 原来的理解 / 写法 | 应改为 |
|---|---|
| `char str[]` 连续声明两次 | 同一作用域不能重名；用 `chars` 与 `str` 区分两个例子 |
| `{ 'a','b','c','d' }` 是字符串 | 它只是字符数组；没有 `\0` 就不能交给字符串函数 |
| `strcpy` 只复制终止字符之前的内容 | 它会复制普通字符，并把末尾 `\0` 一起复制过去 |
| `strcat` 只复制终止字符之前的内容 | 它覆盖目标原来的 `\0`，再复制源字符串及其 `\0` |
| `strstr` 判断是否包含 | 它返回首次出现位置；判断时写 `found != nullptr` |
| `int len = strlen(str)` | 更准确写成 `std::size_t len = std::strlen(str)` |
| 输入长度不确定就直接读入小数组 | 原生字符数组容量固定，必须提前留空间并限制输入长度 |

> [!success] 本节只记住三件事
> 1. C 字符串一定以 `\0` 结束；`strlen` 不计算它，但复制和拼接必须为它留位置。
> 2. `strcpy`、`strcat` 的目标数组必须足够大；`strcat` 从目标原来的 `\0` 处开始写。
> 3. `strstr` 返回指针或 `nullptr`；`memset`、`memcpy` 操作的是原始字节，不是字符串专用函数。

## 🔗 关联

- [[../10月11日/B2109_统计数字字符个数]]
- [[C++字典（呕心沥血版）#8. C 风格字符串与字符数组]]
- [[README]]
- [[深坑！]]
