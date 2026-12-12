---
tags: [学科笔记, Cpp, string, 字符串, 输入输出, 范围for]
cssclasses: [cpp-learning-note]
日期: 2026-10-15
来源代码: D:\CPPs\.vscode\string.cpp
类型: 源码学习笔记
状态: 已按原稿模块整理并补齐聊天疑问，待独立练习
---

# string 字符串基础与常用函数

> [!note] 本次整理范围
> 按源码顺序学习：初始化 → 输入输出与遍历 → 常用函数。原稿是知识点草稿，不是某道 B 题的提交。下文区分原稿已有内容、聊天补充和整理修正；整理完成不表示已经独立掌握。

- [原稿字节一致副本](原始/string.cpp)（原位置 `D:\CPPs\.vscode\string.cpp` 未修改）
- [可运行整理版](string字符串基础_整理版.cpp)（含 C++20 的前后缀方法）
- [返回 C++ 索引](../../README.md)

## 一、从字符数组过渡到 string

`string` 是标准库提供的字符串类型，可以自动管理字符存储和长度。需要 `#include <string>`；本笔记示例使用 `using namespace std;`。

| 任务 | 以前的 C 风格字符数组 | string |
|---|---|---|
| 创建 | `char s[101] = "abc";` | `string s = "abc";` |
| 复制内容 | `strcpy(dst, src)`，目标容量要足够 | `dst = src` |
| 长度 | `strlen(s)`，从当前指针读到 `\0` | `s.size()` 或 `s.length()` |
| 读整行 | `cin.getline(s, 101)` | `getline(cin, s)` |
| 访问字符 | `s[i]`，下标从 0 开始 | `s[i]`，同样从 0 开始 |
| 截取 | 自己定位并复制、补结束符 | `s.substr(pos, count)` |
| 查找 | `strstr` 返回地址或空指针 | `s.find` 返回下标或 `string::npos` |

`string` 不需要手动为结尾 `\0` 预留数组位置；长度由对象管理。它可以增长，但可用内存仍有限。本文示例都使用英文字符；UTF-8 中文通常占多个字节，`size()` 和单个 `char` 的下标不直接等于汉字数量。

## 二、初始化：逐条对应原稿的十种写法

先令 `string str1 = "012345";`。除了第一行，下面的构造都以它保持不变为前提。

| 原稿代码 | 结果 | 含义 |
|---|---|---|
| `string str1 = "012345";` | `012345` | 用字符串字面量初始化 |
| `string str2 = str1;` | `012345` | 复制 str1，得到独立对象 |
| `string str3(6, '#');` | `######` | 放入 6 个字符 `#` |
| `string str4(str1);` | `012345` | 用括号形式复制 str1 |
| `string str5("012345");` | `012345` | 用字面量直接构造 |
| `string str6(str1, 2);` | `2345` | 从 str1 下标 2 开始复制到末尾 |
| `string str7(str1, 2, 2);` | `23` | 从下标 2 开始，复制 2 个字符 |
| `string str8("012345", 2);` | `01` | 从字面量开头复制 2 个字符 |
| `string str9({48, '1', '2'});` | `012`（本机编码） | 按字符初始化列表逐个构造 |
| `string str10(str1.begin()+1, str1.end()-1);` | `1234` | 复制左闭右开的迭代器区间 |

这些是不同的构造函数重载：参数的类型、个数决定调用哪一种，不能只看都有数字 `2` 就认为作用相同。[标准草案：string 构造函数](https://eel.is/c++draft/string.cons)

### 1. str7 中两个 2 的作用

```text
字符：0 1 2 3 4 5
下标：0 1 2 3 4 5
          └─┘
     从下标 2 开始，取 2 个字符 → "23"
```

`string 新对象(原 string, 起始下标, 个数)` 中，第三个参数是个数，不是结束下标。修改新对象不会改动原对象。

### 2. str6 与 str8 为什么不同

```cpp
string base = "012345";
string from_index(base, 2);    // string 对象 + 起点 → "2345"
string first_two("012345", 2); // 字符串字面量 + 个数 → "01"
```

对于从另一个 string 截取的构造，起点等于原长度得到空字符串；起点大于长度会抛出 `out_of_range`；请求的个数超过剩余字符数时，只复制剩余部分。字面量加个数的形式则要求原字符范围确实足够，不能把越界长度交给它。

### 3. str9：48 如何进入字符串

`{48, '1', '2'}` 是字符初始化列表。48 在这里被转换为一个字符；本机 ASCII 兼容编码中编号 48 是 `'0'`，结果为 `"012"`。它不是把整数转换为十进制文字 `"48"`。原注释“48 转换成 ascii 码”应理解为“把数值当作字符编码来生成字符”。若要直接表达字符零，写 `{'0', '1', '2'}` 更清楚，也不依赖 48 的编码含义。

### 4. str10：迭代器和数组下标衔接

```text
str1:         0 1 2 3 4 5 [末尾之后]
begin()+1:      ↑
end()-1:               ↑
取值范围：     包含字符1至4，在字符5之前停止
实际取出：     1 2 3 4
```

更准确地说，范围是 `[begin()+1, end()-1)`：包含下标 1，不包含下标 5。`end()` 是末尾之后的位置，不能解引用。这里原字符串长度为 6，区间合法；不要对空字符串照抄 `begin()+1`、`end()-1`。

## 三、输入输出：为什么要读取整行

### 1. cin >> 与 getline

| 输入 `I am a student.` | 本次保存到 str 的内容 |
|---|---|
| `cin >> str;` | `I` |
| `getline(cin, str);` | `I am a student.` |

`cin >> str` 跳过开头空白，读到后面的空白停止；`getline` 从当前位置读到换行，保留行内空格，取走换行但不把换行存入字符串。`cout << str` 输出内容，若想换行要加 `<< '\n'`。

独立读取整行的例子：

```cpp
string str;
getline(cin, str);
cout << str << '\n';
```

### 2. 原稿把两种输入连着写会发生什么

```cpp
cin >> str;
cout << str;
getline(cin, str);
```

第二次读取从输入流的当前位置继续，并不会自动跳到下一整行。

| 输入流中已有的内容 | `cin >> str` 后 | 紧接着 getline 得到 |
|---|---|---|
| `hello\n` | str 为 `hello`，换行还留着 | 空字符串，立即取走换行 |
| `I am a student.\n` | str 为 `I`，剩余部分以空格开头 | ` am a student.`，含开头空格 |

若目标是读完一个数或一个词后，再读取**下一行**，可以先丢弃本行剩余内容直到换行：

```cpp
// 另需 #include <limits>
int n;
string line;
cin >> n;
cin.ignore(numeric_limits<streamsize>::max(), '\n');
getline(cin, line);
```

`ignore` 的两个参数表示“最多跳过多少个字符”和“遇到哪个字符就结束”；这里用最大数量，直到取走换行。如果你需要保留本行剩余文字，就不要丢弃它，而应直接 getline。[标准草案：string 输入输出](https://eel.is/c++draft/string.io)

补充写法 `getline(cin >> ws, line);` 会跳过此前所有连续空白，包括空行和下一行的开头空格；需要保留这些内容时不能照用。`cin.ignore()` 不带参数只丢弃一个字符，不能普遍替代“丢弃一整行剩余内容”。

## 四、遍历与下标：和 vector 怎么对应

### 1. 下标从 0 开始

```text
str = "hello"
字符：h e l l o
下标：0 1 2 3 4
```

`str[1]` 是字符 `'e'`，类型为字符引用（可用于读取字符值或修改）。`str.size()` 为 5，普通字符下标范围是 `0` 到 `size()-1`。

```cpp
string str = "hello";
str[0] = 'H';
for (size_t i = 0; i < str.size(); ++i) {
    cout << str[i];
}
// 输出 Hello
```

`size_t` 是表示长度、下标常用的无符号整数类型。遍历条件用 `<`，不把 `size()` 当作最后一个普通字符的下标。补充：C++11 起 `str[str.size()]` 可读取结尾的零字符，但不要把它算进正文或改成非零字符；更大的下标不能访问。`at(i)` 会检查边界，`i >= size()` 时抛出 `out_of_range`。

### 2. for (char& c : str) 拆开理解

```cpp
string str = "cat";
for (char& c : str) {
    c = 'X';
}
// str 变为 "XXX"
```

| 轮次 | c 是谁的别名 | 修改后 str |
|---|---|---|
| 1 | str[0] | Xat |
| 2 | str[1] | XXt |
| 3 | str[2] | XXX |

`char& c` 是声明引用：c 是原字符的别名；这里的 `&` 不是单独执行取地址运算。冒号右边是要遍历的容器，花括号里是每个元素都要做的操作。原稿循环体为空，只有遍历，没有处理。

| 写法 | c 的含义 | 给 c 赋值是否修改原元素 |
|---|---|---|
| `for (char c : str)` | 当前字符的副本 | 否 |
| `for (char& c : str)` | 当前字符的引用 | 是 |
| `for (const char& c : str)` | 只读引用 | 不允许通过 c 修改 |

与 vector 的遍历规则相同，区别是元素类型：`string` 的元素是 char，`vector<int>` 的元素是 int，`vector<string>` 的元素是 string。`for (auto& x : 容器)` 可以自动推导引用的元素类型。遍历期间若要插入、删除字符，应另行设计遍历方式，避免原来的引用或迭代器失效。

## 五、常用函数：位置参数与字符串状态

### 1. 先记住谁修改原对象

| 方法 | 主要参数 | 是否修改调用它的字符串 | 本例结果 |
|---|---|---|---|
| `insert(pos, text)` | 在 pos 之前插入 | 是 | abc → adefbc |
| `erase(pos, count)` | 从 pos 开始删除 count 个 | 是 | abefbc → afbc |
| `erase(pos)` | 从 pos 删除到末尾 | 是 | afbc → a |
| `append(text)` | 在末尾追加 | 是 | a → a??bc |
| `replace(pos, count, text)` | 用 text 替换一段 | 是 | a??bc → axyzbc |
| `find(text, pos)` | 从 pos 起找首次匹配，默认 pos=0 | 否 | 返回下标或 npos |
| `substr(pos, count)` | 从 pos 起复制 count 个，省略则取到末尾 | 否 | hello → 新字符串 llo |
| `starts_with(prefix)` | 检查开头，C++20 | 否 | 返回 bool |
| `ends_with(suffix)` | 检查结尾，C++20 | 否 | 返回 bool |

### 2. insert：原注释需要修正

```cpp
string str = "abc";
str.insert(1, "def");
// str == "adefbc"
```

拆成 `"a" + "def" + "bc"`。原注释 `"abefbc"` 少了插入的 d，且把位置理解错了；应是 **adefbc**。`insert(1, ...)` 在下标 1 的字符 b 之前插入。

### 3. erase：原稿在删除前重新赋值了

```cpp
str = "abefbc"; // 这是主动重置，不是上一次 insert 的实际结果。
str.erase(1, 2); // 删掉 b、e，剩下 "afbc"。
str.erase(1);    // 从 f 开始删到末尾，剩下 "a"。
```

第二个参数 `2` 是删除个数；只给起点就删除到末尾。这两次删除连续发生，第二次的起点以第一次删除后的字符串为准。

### 4. append 与 replace

```cpp
string a = "a";
a.append("??bc");        // "a??bc"
a.replace(1, 2, "xyz");  // "axyzbc"
```

替换可以看成三段：`"a" + "xyz" + "bc"`。删掉的是从下标 1 开始的两个问号；新片段有三个字符，所以总长度从 5 变成 6。替换的新旧片段长度不必相等。

## 六、find 与 string::npos：本轮聊天重点

```cpp
string b = "this is island";
auto pos_first = b.find("is");      // 2
auto pos_next = b.find("is", 3);    // 5
auto pos_missing = b.find("that");  // string::npos
```

```text
字符：t h i s 空格 i s 空格 i s l a n d
下标：0 1 2 3   4 5 6   7 8 9 10 11 12 13
```

- `find` 返回匹配起始下标，从 0 开始，不加 1。
- 第一次匹配是 this 内部的 is，不要求完整单词。
- `find("is", 3)` 从下标 3（包含该位置）向后找；返回原字符串的绝对下标 5，不是相对距离。
- 找不到返回 `string::npos`，查找不会修改原字符串。[标准草案：string 查找](https://eel.is/c++draft/string.find)

`string::npos` 是 string 类型里定义的特殊位置常量。类型是无符号整数 `string::size_type`，不固定为 `unsigned long long`，也不是布尔值。原稿在注释中把平台相关的底层类型写死了，应改成上述标准类型。

```cpp
if (pos_missing == string::npos) {
    cout << "没找到";
} else {
    cout << "下标是 " << pos_missing;
}
```

**比较表达式** `pos_missing == string::npos` 的结果才是 bool。找不到时它为 true，找到时为 false。

不要直接写 `if (b.find("this"))`：下标 0 会被当成 false，而 npos 作为非零值又会被当成 true，正好不能表达“是否找到”。接收结果用 `auto` 或 `string::size_type`，避免用 int 缩窄结果。

原注释里 `find(...) == -1`：npos 可以理解为把 -1 转换成无符号位置类型后得到的最大值。在这个类型的比较中，-1 往往也会转换成该值，但会隐藏类型转换、可能引发警告；统一直接比较 `string::npos`。它在查找场景表示没找到，在某些长度参数中还能表示取剩余全部字符。[Microsoft：npos 类型与比较](https://learn.microsoft.com/en-us/cpp/standard-library/basic-string-class?view=msvc-170#npos)

## 七、substr：从谁身上取，结果交给谁

原稿写成 `string sub_f = sub_f.substr(2, 3);`，是在 sub_f 自身构造完成前就调用它的方法，不能这样使用。应从已有的 f 截取：

```cpp
string f = "hello";
string sub_f = f.substr(2, 3); // "llo"
string tail_f = f.substr(1);  // "ello"
// f 仍然是 "hello"。
```

| 部分 | 含义 |
|---|---|
| `f.substr(...)` | 从已有的 f 取字符 |
| `2` | 起始下标，从第三个字符开始 |
| `3` | 最多复制三个字符 |
| `string sub_f = ...` | 用返回的新字符串初始化 sub_f |

起点等于 `f.size()` 得到空字符串；起点大于长度抛出 `out_of_range`；个数超过剩余长度会截到末尾。`substr` 不会像 `strtok` 一样把源字符串中的分隔符改成 `\0`。

## 八、前后缀检查与标准版本

```cpp
// C++20
string f = "hello";
bool has_prefix = f.starts_with("hel"); // true
bool has_suffix = f.ends_with("llo");  // true
cout << boolalpha << has_prefix << ' ' << has_suffix;
```

原稿把调用对象写成 sub_f 和 str，不能保证这两个结果为 true：修正后的 sub_f 是 llo，并不以 hel 开头；前面被删成 a 的 str，也不以 llo 结尾。要检查 hello，就对 f 调用。

这两个成员方法从 **C++20** 开始可用。G++ 编译用 `-std=c++20`；选 C++17 时不能直接调用。[Microsoft：starts_with](https://learn.microsoft.com/en-us/cpp/standard-library/basic-string-class?view=msvc-170#starts_with)、[ends_with](https://learn.microsoft.com/en-us/cpp/standard-library/basic-string-class?view=msvc-170#ends_with)

C++17 可用前面已学的截取与比较表达同样的检查：

```cpp
string f = "hello";
string prefix = "hel", suffix = "llo";
bool has_prefix = f.size() >= prefix.size()
    && f.substr(0, prefix.size()) == prefix;
bool has_suffix = f.size() >= suffix.size()
    && f.substr(f.size() - suffix.size()) == suffix;
```

后缀写法先判断长度，利用 `&&` 从左到右的短路规则，再做无符号长度相减；防止短字符串的减法下溢。`boolalpha` 让 cout 输出 true/false；默认布尔输出是 1/0。

## 九、字符串与数字互转

```cpp
string g = "123";
int number = stoi(g);                 // int 123
long long large_number = stoll(g);    // long long 123
string number_text = to_string(number); // string "123"
```

| 函数 | 方向 | 结果类型 |
|---|---|---|
| `stoi` | 数字文字 → 整数 | int |
| `stoll` | 数字文字 → 较大整数 | long long |
| `to_string` | 数值 → 字符串 | string |

`"123"` 是三个字符，`123` 是一个整数；打印出来可能一样，参与运算的规则不同。原稿的 int i 与 string i 在同一作用域重名，改用 number 和 number_text 区分。

补充边界，暂不展开异常处理语法：

- `stoi("123abc")` 可转换开头的数字，得到 123；不能把“转换成功”当成“整串都是数字”。
- 没有可转换的数字（如 `"abc"`、空字符串）会抛出 `invalid_argument`。
- 超出目标类型表示范围会抛出 `out_of_range`；stoll 的范围也有限。

这些行为按标准草案与官方库文档核对，边界也纳入本地测试。[标准草案：string 数字转换](https://eel.is/c++draft/string.conversions)

## 十、原稿修正清单

| 原稿问题 | 整理方式 |
|---|---|
| insert 注释写 abefbc | 改为 adefbc，解释插在下标之前 |
| 输入两个方法连用，没有区分流中剩余内容 | 分别讲清整行输入、余行和下一行 |
| 范围 for 空循环 | 补上读取与引用修改的实际效果 |
| 同一作用域三次声明 int pos | 使用 pos_first、pos_next、pos_missing |
| int 接收 find、npos 类型写死 | 改用 auto，说明 string::size_type |
| 从尚未构造好的 sub_f 取子串 | 改为 f.substr，并用不同结果变量 |
| sub_f 重复声明 | 第二个结果命名为 tail_f |
| 对错误对象调用前后缀方法 | 都对明确为 hello 的 f 检查 |
| 原稿未注明 starts_with/ends_with 版本 | 标为 C++20，另给 C++17 对应写法 |
| i 多次声明且用于两种类型 | 改为 number / number_text |

原稿以 C++20 做语法检查仍因重复声明而编译失败；未运行原稿，不把注释中的预期值当作实际运行结果。

## 十一、完整可运行示例

示例与 [整理版源码](string字符串基础_整理版.cpp) 一致。输入三行：

```text
I am a student.
hello
  next line
```

输入相关输出应包含 `line=[I am a student.]`、`word=[hello]`、`next_line=[  next line]`，第三行的两个开头空格被保留。完整程序还会依次打印初始化、遍历和各函数的结果。

```cpp
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// 包含 starts_with / ends_with，请使用 C++20 编译。
int main() {
    // 1. 初始化：同原稿顺序，打印每种构造方式的结果。
    string str1 = "012345";
    string str2 = str1;
    string str3(6, '#');
    string str4(str1);
    string str5("012345");
    string str6(str1, 2);
    string str7(str1, 2, 2);
    string str8("012345", 2);
    string str9({48, '1', '2'});  // 本机 ASCII 兼容编码中，48 对应 '0'。
    string str10(str1.begin() + 1, str1.end() - 1);

    cout << "str1=" << str1 << '\n';
    cout << "str2=" << str2 << '\n';
    cout << "str3=" << str3 << '\n';
    cout << "str4=" << str4 << '\n';
    cout << "str5=" << str5 << '\n';
    cout << "str6=" << str6 << '\n';
    cout << "str7=" << str7 << '\n';
    cout << "str8=" << str8 << '\n';
    cout << "str9=" << str9 << '\n';
    cout << "str10=" << str10 << '\n';

    // 2. 输入输出：先独立读整行，再演示 >> 后转到下一行。
    // 输入三行：第一行是句子，第二行是一个词，第三行是另一句子。
    string line;
    if (!getline(cin, line)) return 0;
    cout << "line=[" << line << "]\n";

    string word;
    if (!(cin >> word)) return 0;
    cout << "word=[" << word << "]\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (!getline(cin, line)) return 0;
    cout << "next_line=[" << line << "]\n";

    // 范围遍历：读字符用副本；引用可修改原字符。
    string letters = "cat";
    cout << "traverse=";
    for (char c : letters) {
        cout << c << ' ';
    }
    cout << '\n';
    for (char& c : letters) {
        c = 'X';
    }
    cout << "changed=" << letters << '\n';
    cout << "size=" << letters.size() << '\n';
    cout << "index1=" << letters[1] << '\n';

    // 3. 常用函数：每个例子都明确当前字符串的状态。
    string str = "abc";
    str.insert(1, "def");
    cout << "insert=" << str << '\n';  // adefbc
    str = "abefbc";  // 和原稿一样，删除前主动重置内容。
    str.erase(1, 2);
    cout << "erase_count=" << str << '\n';  // afbc
    str.erase(1);
    cout << "erase_tail=" << str << '\n';  // a

    string a = "a";
    a.append("??bc");
    cout << "append=" << a << '\n';
    a.replace(1, 2, "xyz");
    cout << "replace=" << a << '\n';

    string b = "this is island";
    auto pos_first = b.find("is");
    auto pos_next = b.find("is", 3);
    auto pos_missing = b.find("that");
    cout << "find_first=" << pos_first << '\n';
    cout << "find_from3=" << pos_next << '\n';
    cout << boolalpha;
    cout << "not_found=" << (pos_missing == string::npos) << '\n';

    string f = "hello";
    string sub_f = f.substr(2, 3);
    string tail_f = f.substr(1);
    cout << "substr_count=" << sub_f << '\n';
    cout << "substr_tail=" << tail_f << '\n';
    cout << "source=" << f << '\n';
    cout << "starts=" << f.starts_with("hel") << '\n';
    cout << "ends=" << f.ends_with("llo") << '\n';

    string g = "123";
    int number = stoi(g);
    long long large_number = stoll(g);
    string number_text = to_string(number);
    cout << "stoi=" << number << '\n';
    cout << "stoll=" << large_number << '\n';
    cout << "to_string=" << number_text << '\n';
    return 0;
}
```

## 十二、验证与学习状态

整理版使用 G++ 16.1.0，以 `-std=c++20 -Wall -Wextra -pedantic -Werror` 编译通过，无警告；3 组完整输入输出逐行核对通过（正常句子、空行、开头空格与制表符）。另用临时验证程序在 C++17 和 C++20 下各通过 10 类检查：构造、输入流状态、引用遍历、下标、修改方法、查找、npos 类型、子串边界、前后缀、数字转换。C++17 验证的是兼容表达式，完整整理版仍要求 C++20。

笔记完整代码与整理版源码一致；本次新增 15 个本地链接和相关锚点已核对。源文件与原稿副本字节一致，SHA-256 均为 `A181AB15D5CA9F3964A643179C980EECD7ADDB5377D60A2D9EF0673968229B41`。

- 原稿已涉及：十种构造写法、输入输出、范围遍历、增删改查、子串、前后缀、数字转换。
- 本轮补齐：参数对照、下标与逐轮状态、getline 输入流位置、引用与副本、npos 的类型和判断、边界及标准版本。
- 学习状态：已有讨论与可运行范例，尚不能据此认定全部掌握；异常处理、编码专题未展开。
- 验证限制：未人工检查 Obsidian 阅读视图、手机排版；未修改源目录的 VS Code 配置，也未验证 Code Runner 按钮执行。

## 十三、复习题

1. `string a("abcdef", 3);` 与 `string b(string("abcdef"), 3);` 的结果分别是什么？为什么？
2. `string s = "cat";`，把范围 for 中的 `char& c` 改成 `char c` 后，对 c 赋值会怎样？
3. 为什么 `if (s.find("c"))` 无法正确表示“找到了 c”？如何修正？

## 十四、关联入口

- [B3713：范围循环与 format 参数编号](B3713_对了，还有花，少女，银河.md)
- [B3976：字符筛选、append 与 erase 下标](B3976_交题解.md)
- [C++ 字典](../../C++字典（呕心沥血版）.md#10.%20string%20字符串)
- [易错点总表](../../深坑！.md)
- [字符数组与 C 风格字符串](../10月8日/字符数组与C风格字符串.md)
- [B2121 最长最短单词](B2121_最长最短单词.md)
