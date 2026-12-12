---
tags: [学科笔记, Cpp, 字符串, find, npos, while, continue]
cssclasses: [cpp-learning-note]
日期: 2026-10-17
来源代码: D:\CPPs\.vscode\B3663.cpp 及本轮聊天疑问
状态: 查找计数代码已验证，返回值与循环判断仍待独立巩固
---

# B3663 Luogu Academic

> [!note] 核心流程
> 先查第一处；当前找到了就计数，再查下一处；找不到时结束。index 保存位置，不是布尔值；while 是否执行，由 index 与 string::npos 的比较结果决定。

## 一、题意、样例与文件

B3663「[语言月赛202209] Luogu Academic」：输入仅由小写英文字母组成的字符串S，统计连续子串 luogu 出现的次数，输出一个整数。不能把不相邻的 l、u、o、g、u 拼起来计数。

输入长度1到10^6；前30%长度小于5，另30%只含l、u、o、g四种字符。目标串长度固定为5，答案最大为200000，int 足以保存 cnt。

```text
输入：luoluoguluogu
输出：2
```

- [用户本地原稿](原始/B3663.cpp)：从源文件逐字节复制，源文件未改。本地版本已去掉末尾 continue，仍使用 int index；与聊天初稿的区别在此注明。
- [整理版源码](B3663_LuoguAcademic_整理版.cpp)：保持原来的 find+while 算法，使用 auto 保存返回值，不保留多余的末尾 continue。

## 二、find 返回什么

find 返回第一次匹配的起始下标，下标从0开始；没找到返回 string::npos。准确返回类型是 string::size_type，一种无符号整数类型，适合用 auto 接收。

以 `string str="hello";` 为例：

| 表达式 | 返回值 | 含义 |
|---|---|---|
| str.find("he") | 0 | 在开头找到 |
| str.find("ll") | 2 | 第一个匹配从下标2开始 |
| str.find('o') | 4 | 也可以查找单个字符 |
| str.find("abc") | string::npos | 没找到 |

不要直接 `if (str.find("he"))` 判断是否找到：找到下标0时会转成false，而npos不表示布尔false。应与 string::npos 比较。npos 是找不到的位置标记，不是字符串，也不是一个固定的 bool 类型。

## 三、第二个参数是查找起点

```cpp
str.find("XXX", b)
```

含义：从原字符串的下标b开始向后查找XXX，包含b；第二个参数不是查找长度。返回值仍是原字符串的绝对下标，不是减去b之后的偏移。

以 `string str="abcabc";` 为例：

```text
字符：a b c a b c
下标：0 1 2 3 4 5
```

| 表达式 | 返回值 | 说明 |
|---|---|---|
| str.find("bc") | 1 | 默认从0开始 |
| str.find("bc", 2) | 4 | 跳过起点在1的匹配，找到后面的bc |
| str.find("abc", 3) | 3 | 起点本身可以匹配 |
| str.find("bc", 5) | string::npos | 从5开始没有完整bc |

## 四、三个变量与循环顺序

| 对象 | 保存什么 |
|---|---|
| str | 原输入字符串，不在循环里改变 |
| index | 当前已经找到的一处匹配的起始下标；找不到为npos |
| cnt | 已经计入答案的匹配数 |

```text
先执行 find，取得第一处 index
              ↓
判断 index != string::npos
    假 → 结束循环，输出cnt
    真 → cnt增加1，统计当前这一处
              ↓
从 index+1 开始找下一处，将返回值写回index
              ↓
回到 while 条件判断
```

find 不会自动改变cnt；计数由 ++cnt 完成。find 也不会自动把下一处写回index，必须用赋值语句保存返回值。

每轮开始时，index 要么是当前待计数的匹配起点，要么是npos；cnt 已记录更早找到的匹配。只有条件为真时才计数，所以找不到不会凭空增加一次。

## 五、样例逐轮走查

```text
下标： 0 1 2 3 4 5 6 7 8 9 10 11 12
字符： l u o l u o g u l u  o  g  u
```

匹配起点为3和8，返回值不是匹配结束下标。

| 阶段 | 条件检查时的index | cnt变化 | 查找下一处 | 更新后的index |
|---|---|---|---|---|
| 初始化 | 第一次find得到3 | cnt=0 | 尚未进入循环 | 3 |
| 第1轮 | 3 != npos，真 | 0→1 | 从3+1=4开始 | 8 |
| 第2轮 | 8 != npos，真 | 1→2 | 从8+1=9开始 | npos |
| 再判断 | npos != npos，假 | 保持2 | 不执行循环体 | npos |

`index = str.find("luogu", index + 1);` 先计算右边，再赋给左边。例如旧index为3，先计算起点4，find返回8，最后index才变成8；不是简单执行index++，也不代表新匹配就在下一个字符。

如果从index本身重新找，就会再次找到当前同一处，index不前进，可能无限循环。index+1跳过当前匹配起点，也保留了其他问题中重叠匹配的可能；本题继续使用这一步长即可。

## 六、输入awa，为什么一次也不循环

本轮疑问：一开始就返回npos，while是不是会一直进行？

```text
str="awa"
find("luogu")返回npos
index=npos，cnt=0

while条件：index != npos
代入后：  npos != npos
结果：    假

直接跳过整个循环，输出0。
```

| 条件 | 表示什么 |
|---|---|
| index != string::npos | 找到了，进入循环处理 |
| index == string::npos | 没找到 |

!= 表示“不等于”。while只在条件为真时执行；第一次为假就一次不执行，不是进入循环后才检查。相反，index为0时，0与npos不同，表示确实在开头找到了，应正常计数。

## 七、末尾continue有无区别

聊天初稿在更新index后写了continue：

```cpp
while (index != string::npos) {
    ++cnt;
    index = str.find("luogu", index + 1);
    continue;
}
```

continue跳过本轮剩余语句，回到while的条件判断。但这里它已经是最后一句，后面没有语句，所以删掉后流程不变；到达循环体的右大括号本来也会回到条件判断。

若把continue挪到更新index之前，则更新永远执行不到：

```cpp
while (index != string::npos) {
    ++cnt;
    continue;
    index = str.find("luogu", index + 1); // 无法执行
}
```

初次找到时index始终不变，条件一直为真，会不断计数，无法正常结束。这里依据控制流解释，没有执行无界循环来做测试。初次没找到时仍会直接跳过循环体，不会执行continue。

## 八、完整整理代码

与独立整理版源码一致：

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string str;
    cin >> str;

    // find 返回起始下标或 string::npos，用 auto 保持类型一致。
    auto index = str.find("luogu");
    int cnt = 0;

    while (index != string::npos) {
        ++cnt;  // 统计当前已经找到的这一处。
        // 从当前起点后一位继续找，返回值仍是原串中的下标。
        index = str.find("luogu", index + 1);
    }

    cout << cnt << '\n';
    return 0;
}
```

原稿int接收find返回值时需要类型转换，且与无符号npos比较会产生警告。不能因此断言原稿所有计数都错误：本机原稿测试通过；整理版用auto保留返回类型，避免这一转换和比较警告。

固定目标长度为5，查找起点持续向后推进，时间O(|S|)；除输入字符串外，额外空间O(1)。不需要删除字符串或用continue强行推进。

## 九、验证与学习状态

本机G++ 16.1.0，整理版与末尾保留continue的临时对照版均以 `-std=c++17 -Wall -Wextra -pedantic -Werror` 编译无警告；本地原稿以同样前三个警告选项、但不加Werror编译，出现有符号/无符号比较警告。

三版各通过以下12组输入输出核对，预期值由独立的逐起点切片比较计算，没有复用find循环作为判定器：

| 用例 | 预期 |
|---|---|
| luoluoguluogu | 2 |
| awa | 0 |
| l | 0 |
| luog | 0 |
| luogu | 1，匹配从下标0开始 |
| luoguxxx | 1，匹配在开头 |
| xxxluogu | 1，匹配在末尾 |
| luoguluogu | 2，相邻匹配 |
| luluoguluoluogu | 2，部分前缀不干扰 |
| luogu重复200000次，共百万字符 | 200000 |
| 百万个a | 0 |
| 999995个a后接luogu | 1，百万字符末尾匹配 |

额外断言验证：find的返回类型、第二参数的查找起点与绝对下标、样例3→8→npos、awa的0次循环、下标0仍表示找到。原稿副本与本轮源文件字节一致，SHA-256为 `3FE9B1C6A8FCD2C6E7909453001CE83308C93CBA51258A31707AA9E3C019A9D7`；源码块和新增链接已核对。

已讲解并整理，不据此认定已独立掌握。验证限于本地命令行、文件和链接检查；未提交在线评测，未检查Obsidian阅读视图、手机排版或Code Runner。

## 十、复习与关联

待独立回答：

1. 输入awa与luogu，进入while的次数分别是多少，判断条件分别是什么？
2. index为3时，`find("luogu", index+1)` 为什么能让index变成8？
3. 把continue放在更新index之前，为什么只有“初次找到”时才会不断循环？

- [string字符串基础与常用函数](../10月15日/string字符串基础与常用函数.md)
- [B2123：连续段状态与末段处理](../10月16日/B2123_字符串p型编码.md)
- [C++字典](../../C++字典（呕心沥血版）.md)
- [易错点总表](../../深坑！.md)
- [返回C++索引](../../README.md)
