---
tags: [学科笔记, Cpp, 字符串, vector, insert, 输入, getline, istringstream, continue, break]
cssclasses: [cpp-learning-note]
日期: 2026-10-17
来源代码: D:\CPPs\.vscode\B3726.cpp 及本轮聊天
状态: 最终整数读取版已修正验证，输入拆分与编号边界待独立巩固
---

# B3726 String Problem P

> [!note] 最终结论
> 1. 主方案按整数读取操作编号和参数；想保留整行文字时，getline读取后还要拆分。
> 2. 字符串编号x、y从1开始，访问vector时减1；“第i个字符后”恰好对应insert位置i，不减1。
> 3. 查询完成后继续处理剩余操作，不能break整个while。最终原稿两处continue均可保留。

## 一、题目、样例与文件

B3726「[语言月赛202303] String Problem P」有n个字符串，需要按顺序处理q次操作：

| 操作 | 含义 |
|---|---|
| 1 x y i | 把当前s_x整体插入到当前s_y第i个字符之后，更新s_y |
| 2 y | 输出当前s_y |

输入先给n、q，再给n个初始字符串，最后给q条操作。n、q均为1到10，初始字符串长度1到10；字符串编号x、y为1到n，i为1到操作时的目标串长度。60%数据在末尾插入。长度限制10只针对初始输入，执行插入后可以继续增长。

### 样例1

```text
2 2
a
b
1 1 2 1
2 2
```

输出：

```text
ba
```

### 样例2

```text
3 6
abc
ijk
xyz
1 2 3 2
1 1 3 5
1 3 1 1
2 1
2 2
2 3
```

输出：

```text
axyijkabczbc
ijk
xyijkabcz
```

归档文件：

- [用户最终原稿](原始/B3726.cpp)：逐字节保留本地文件，已使用x-1、y-1，查询后为continue；源文件未修改。
- [整数读取整理版](B3726_StringProblemP_整理版.cpp)：保持用户最终算法和两个continue，整理格式与注释，去掉未使用的format头文件。
- [getline学习版](B3726_StringProblemP_getline学习版.cpp)：补齐本轮“整行和参数先存成string”的学习路径，不取代用户最终采用的主方案。

历史聊天中曾出现字符串参数解析、未减1和查询后break的问题；这些不再归为当前已修正原稿的错误。原稿仍有未使用的format头文件，本轮以C++20编译；整理版与getline学习版以C++17验证。

## 二、主方案：先读操作编号，再读对应参数

```cpp
int head;
cin >> head;
```

head为1时再读取x、y、i，为2时读取y。cin按空白分隔读取，空格和换行都可以分隔整数，不需要先把每行拼成字符串。

输入 `1 2 1 2` 时，依次得到head=1、x=2、y=1、i=2，意思是把第2个字符串插入第1个字符串的第2个字符后。

## 三、先区分这几个字符串对象

| 对象 | 保存什么 | 不能混淆的地方 |
|---|---|---|
| str | vector<string>，全部待操作的字符串 | str[2]是第3个数据字符串，不是操作中的某个参数 |
| q_str | 可选方案中保存一整行操作 | 如"1 10 2 10"，包含空格 |
| q_str[0] | 整行的第一个char | 可能是字符'1'，不是整数1 |
| op | 从操作行中拆出的编号字符串 | 内容如"1"或"2" |
| sx、sy、si | 拆出的参数字符串 | 内容如"10"，可用stoi转成整数 |

历史写法 `stoi(str[2])` 读取的是容器第3个数据字符串；输入字符串可能是abc等文字，并非操作参数，也可能根本没有这个下标。

即使改成q_str[2]，得到的也只是一个字符。参数10占两个字符，数字长度变化后空格位置也变化，不能依靠固定字符下标拆分操作。

## 四、编号减1，插入位置不减1

题目的第1、2、3个字符串，对应vector的下标0、1、2，因此s_x写成str[x-1]，s_y写成str[y-1]。

```cpp
str[y - 1].insert(i, str[x - 1]);
```

insert(pos,text)表示在目标串下标pos的字符之前插入text。以abc为例：

```text
题目字符编号：1 2 3
C++字符下标： 0 1 2
字符：       a b c
```

“第2个字符b后面”就是“下标2的c前面”，所以调用insert(2,"xyz")会得到abxyzc。两种编号转换的含义不同，不能把i也减1。

| 操作中的位置 | insert的效果 |
|---|---|
| i=1 | 插入第1个字符之后 |
| i=目标串当前长度 | 插入末尾 |

当x与y不同，只更新目标串；源串保持原样。当x==y时，同一字符串插入自身，也属于题目允许的情况，已验证。

### 样例2的状态变化

| 阶段 | s1 | s2 | s3 |
|---|---|---|---|
| 初始 | abc | ijk | xyz |
| 1 2 3 2 | abc | ijk | xyijkz |
| 1 1 3 5 | abc | ijk | xyijkabcz |
| 1 3 1 1 | axyijkabczbc | ijk | xyijkabcz |

随后查询1、2、3，按此顺序输出三行。每次插入都使用当时已经更新的字符串，不重新回到初始内容。

## 五、continue与break在本题中的作用

| 语句 | 在while中的作用 | 本题是否合适 |
|---|---|---|
| continue | 跳过本轮剩余语句，回到while条件判断 | 可以，用于继续下一次操作 |
| break | 结束整个while | 不能用于正常查询结束，否则后面的操作被丢弃 |

原先在查询后写break，会在第一次查询后停止处理全部剩余操作。临时反例输入同一个字符串的连续3次查询，错误版只输出1行；正确版本应输出3行。

用户最终原稿在两个分支末尾都使用continue，逻辑正确。第一个continue会跳过后面的if(head==2)，直接处理下一轮；第二个已经位于循环体末尾，删掉也不改变流程。也可以改为if/else if并省略continue，但主整理版保留用户当前结构。

## 六、最终整数读取版完整代码

与独立整理版源码一致：

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<string> str(n);
    for (auto& s : str) {
        cin >> s;
    }

    while (q--) {
        int head;
        cin >> head;
        if (head == 1) {
            int x, y, i;
            cin >> x >> y >> i;
            // 字符串编号减1；第i个字符后对应插入位置i。
            str[y - 1].insert(i, str[x - 1]);
            continue;
        }
        if (head == 2) {
            int y;
            cin >> y;
            cout << str[y - 1] << '\n';
            // 结束本次操作，继续处理剩余操作。
            continue;
        }
    }
    return 0;
}
```

## 七、补充：数字也可以先存成string

```cpp
string sx = "10";
int x = stoi(sx);  // 转成整数10。
```

如果每个参数各存一个字符串，可以直接 `cin >> op >> sx >> sy >> si`，再按需要转换。操作编号为string时写op=="1"；若直接检查char，则应比较q_str[0]=='1'，不是q_str[0]==1。

stoi把一个数字字符串转换成整数，不会自动定位或拆出整行参数；format负责把已有参数生成文字，也不是输入解析工具。本题主方案已经直接读取整数，不需要这两个额外步骤。

## 八、getline语法与混合输入

| 写法 | 作用 |
|---|---|
| cin >> line | 读取一个由空白分隔的字符串，不读取整行 |
| getline(cin,line) | 从当前位置读取到换行，保留空格；换行被取走，不存入line |
| getline(cin,line,',') | 读到逗号；逗号被取走，不存入line |

getline也保留行首空格。比如整行"1 2 1 2"由getline得到完整文字，cin>>line则只得到"1"。

前面用>>读完最后一个初始字符串时，换行可能仍留在输入流中。直接getline可能立即得到空串。为转去读取下一整行，应在while之前执行一次：

```cpp
cin.ignore(numeric_limits<streamsize>::max(), '\n');
```

需要limits头文件。这一步丢弃当前行剩余内容及换行，不是清空后面的全部输入；不要在每条正常操作前重复丢弃一行。

getline只读取整行，并不会自动生成x、y、i。使用sstream头文件的istringstream，把保存的文字当作输入流，再按空白拆参数：

```cpp
istringstream input(q_str);
string op;
input >> op;
```

cin>>从标准输入读取，input>>从已经保存的q_str读取。对于"1 10 2 10"，后续拆得sx="10"、sy="2"、si="10"，再通过stoi获得整数，不受参数位数或多个空格影响。

### 整行读取、参数先存string的完整学习版

与独立getline学习版源码一致：

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<string> str(n);
    for (auto& s : str) {
        cin >> s;
    }

    // 准备读取下一整行：丢弃本行剩余内容与换行。
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (q--) {
        string q_str;
        getline(cin, q_str);
        // 从已保存的整行字符串中，按空白拆出参数。
        istringstream input(q_str);
        string op;
        input >> op;

        if (op == "1") {
            string sx, sy, si;
            input >> sx >> sy >> si;
            int x = stoi(sx);
            int y = stoi(sy);
            int i = stoi(si);
            str[y - 1].insert(i, str[x - 1]);
        } else if (op == "2") {
            string sy;
            input >> sy;
            int y = stoi(sy);
            cout << str[y - 1] << '\n';
        }
    }
    return 0;
}
```

本题操作行保证有合法操作，不额外引入空行重试或复杂错误处理。这个补充方案用于理解整行读取和参数拆分；最终主代码使用更直接的整数读取。

## 九、验证与学习状态

本地G++ 16.1.0；用户最终原稿以C++20，两个整理/学习版以C++17，加 `-Wall -Wextra -pedantic -Werror` 均编译无警告。三版各通过以下12组完整输入输出核对：

| 测试 | 检查内容 |
|---|---|
| 题目样例1 | 输出ba |
| 题目样例2 | 三次更新与三行查询输出 |
| 第一次操作即查询 | getline不会误吃掉第一条操作 |
| 连续3次查询 | 不因break漏掉后续输出 |
| 中间插入并查询源串 | 目标更新，另一个源串不变 |
| 自己插入自己 | abc在第2字符后插入自身，得到ababcc |
| x和i均为10 | 多位参数不会被当成一个字符 |
| 查询第10个字符串 | y减1的上边界 |
| 第1个字符后插入 | i=1的边界 |
| 最后一个字符后插入 | i等于当前长度 |
| 多空格、制表符参数 | 两种输入方式都能拆分 |
| 9次自追加再查询，共10条操作 | 初始长度10增长到5120，位置使用当前长度 |

另用断言验证>>与getline的换行残留、ignore后读取下一行、getline自定义逗号分隔和参数字符串转整数；临时break反例确实只输出1行。没有运行未修复下标的越界代码来判断其偶然结果。

原稿副本与本轮源文件逐字节一致，SHA-256：`122BEE236A668158028E6EB8E1FAE77377E6B64D2A83138442DE7C9807165BF4`。笔记中两份完整代码与独立源码一致，相关索引和新增链接已核对。源目录代码未修改，不新增学习日报。

每次插入主要成本随当前目标串长度和插入内容增长，查询还需输出目标串；n、q均不超过10，直接模拟足够。本题不需要复杂数据结构，注意初始长度上限不是后续长度上限。

学习状态：最终整数读取版已修正并通过测试；整行拆分、编号与下标、continue/break仍待独立练习。验证限于本地命令行与文件检查；未在线提交、未验排Obsidian阅读视图或手机、未测试Code Runner。

## 十、复习与关联

1. 操作1 2 1 2分别更新哪个串？为什么只有x、y减1？
2. 输入1 10 2 10时，为什么固定字符下标不能可靠拆参数？
3. 连续两次查询中，continue和break分别会怎样影响输出？

- [B3663：while与continue](B3663_LuoguAcademic.md)
- [B3997：substr、reverse与分段位置](B3997_小洛的字符串分割.md)
- [B3713：format生成文字与范围循环](../10月15日/B3713_对了，还有花，少女，银河.md)
- [string字符串基础与常用函数](../10月15日/string字符串基础与常用函数.md)
- [C++字典](../../C++字典（呕心沥血版）.md)
- [易错点总表](../../深坑！.md)
- [返回C++索引](../../README.md)
