---
tags: [学科笔记, Cpp, 函数, 参数, 引用, 重载]
cssclasses: [cpp-learning-note]
日期: 2026-10-18
来源代码: D:\CPPs\.vscode\function.cpp
类型: 源码学习笔记
状态: 已逐项核对整理，待独立练习
---

# 函数基础与参数传递

> [!info] 本次整理的范围
> 按 `function.cpp` 的内容顺序核对：函数结构 → 形参与实参 → 返回值 → 默认参数 → 重载 → void → 引用交换 → 容器传参 → 声明与定义。原稿与注释完整保留，修正另存为教学示例。递归、指针和完整的作用域规则尚未系统学习，不据此标记掌握。

## 1. 原稿逐项核对

| 原稿的写法或理解 | 核对结果 | 应当记住的结论 |
|---|---|---|
| `int x, int y` 是 parameter | 正确 | 函数定义中的参数叫形参 |
| `power(2, 3)` 中的 2、3 是 argument | 正确 | 调用时传入的表达式叫实参 |
| return 返回并直接结束函数 | 正确，补充范围 | 结束当前这次函数调用，控制回到调用处 |
| return 不一定在函数末尾 | 正确 | 条件满足时可以提前返回 |
| `res = 1` 旁边写“形参默认值” | 注释位置与概念需修正 | res 是局部变量；默认参数应写在形参声明处 |
| 默认值在“无调用”时使用 | 需修正 | 必须发生调用，只是省略了对应的末尾实参 |
| `double power(double, double)` 做重载 | 声明方式合法，算法有问题 | 小数底数和小数指数是两回事；减 1 计数不适合任意小数指数 |
| C++ 根据参数信息“智能判断” | 方向正确，表述需具体 | 编译器按实参类型、数量和转换规则选择重载，也可能报歧义 |
| void 是“空函数”，不需要 return | 需修正 | void 是无返回值；仍可做很多事，也可以写 `return;` |
| `swap(int& x, int& y)` 交换变量 | 正确 | 引用形参绑定调用者变量，修改能传回去 |
| string/vector 不加 & 就“建空组再赋值” | 需修正 | 传入已有容器变量时，按值形参通常通过复制构造初始化 |
| string/vector 非必要都加 & | 需细分用途 | 要改原对象用 `T&`；只读通常用 `const T&`；需要副本可用 T |
| main 末尾的两个 `void forward...(...);` | 合法声明 | 没有函数体，不会执行操作；也不是函数调用 |

## 2. 一个函数由哪些部分组成？

```cpp
long long power(int x, int y) {
    long long res = 1;
    while (y--) {
        res *= x;
    }
    return res;
}
```

这是“用循环做整数乘方”的函数。本段只适用于非负整数指数、计算过程不超出结果类型范围的情况。

| 部分 | 含义 |
|---|---|
| `long long` | 返回值类型 |
| `power` | 函数名 |
| `(int x, int y)` | 形参列表，接收底数与指数 |
| `{ ... }` | 函数体，真正要执行的代码 |
| `long long res = 1;` | 创建并初始化局部变量 |
| `return res;` | 将结果返回调用处，并结束当前函数 |

这里的 `x`、`y`、`res` 都是函数内的局部名字。调用者不能在函数外直接使用这里的 res；应接收返回值。不同函数中同名的局部变量，也不因此成为同一个变量。

### 形参与实参怎样对应？

```cpp
int base = 2, exponent = 3;
long long answer = power(base, exponent);
```

按照位置对应：`base → x`，`exponent → y`。名字不用一致。当前是按值传参，所以 x、y 是分别用实参值初始化的局部变量。

以原稿 `while (y--)` 为例：后置 `--` 先使用 y 的旧值判断真假，再把 y 减 1。

| 条件判断使用的旧 y | 减 1 后的 y | 是否执行循环体 | res 执行后 |
|---:|---:|---|---:|
| 3 | 2 | 是 | 2 |
| 2 | 1 | 是 | 4 |
| 1 | 0 | 是 | 8 |
| 0 | -1 | 否 | 仍为 8 |

退出后返回 8。**变成 -1 的是形参 y，调用者的 exponent 仍然是 3。** 整理版用 `for` 明确执行 y 次，便于初学时核对次数。

## 3. 返回结果不等于输出结果

原稿：

```cpp
power(2, 3);
```

这次调用计算得到 8，但没有保存或打印它，返回值被丢弃。以下两种写法才会看到 8：

```cpp
long long answer = power(2, 3);
cout << answer << '\n';
// 或直接写：
cout << power(2, 3) << '\n';
```

函数调用本身也可以作为表达式的一部分，例如 `power(2, 3) + 1` 得到 9。

### return 结束的是谁？

原稿 `if (x == 1) return 1;` 是合法的提前返回。执行到这里，本次 power 调用结束，后面的 res 初始化和循环都不再执行；调用者继续执行调用之后的代码。`main` 中的 `return 0;` 则结束 main 的执行。

`break` 退出最近一层循环或 switch；`return` 直接退出当前函数，即使它写在多层循环中。`return` 后面的表达式负责提供返回值，函数调用并不会自动执行 cout。

对于普通的非 void 返回值函数，应保证所有正常结束路径返回结果；不能把 main 允许省略末尾 `return 0;` 的特殊规则套到所有函数。[标准规则：return](https://eel.is/c++draft/stmt.return)

## 4. 默认参数：省略的是实参，不是调用

原稿的 `long long res = 1;` 是局部变量初始化。真正的默认参数应写成：

```cpp
long long power(int x, int y = 2); // 声明时为 y 指定默认值。

// 调用示例：
// power(3)     等价于这里的 power(3, 2)，结果为 9。
// power(3, 4)  显式传入 y = 4，结果为 81。
```

没有调用 power，它就不会因为有默认参数而自动执行。调用 `power(3)` 时仍有两个形参，只是第二个实参由默认值补上。

普通函数的默认参数从末尾往前安排：

```cpp
int f(int a, int b = 2);     // 可以省略末尾 b。
// int g(int a = 1, int b);  // 这段独立声明不合法：后面的 b 没有默认值。
// f(, 3);                  // 不存在这种“跳过前面实参”的调用写法。
```

整理版把默认值写在 main 之前的函数声明中，后面的定义不再重复。调用点需要能看到默认参数声明。[标准规则：默认参数](https://eel.is/c++draft/dcl.fct.default)

## 5. 函数重载：同名，参数列表不同

原稿的两个 power 参数类型不同，因此构成合法重载。选择依据是调用时的实参类型与匹配规则，不是变量名，也不是准备接收结果的变量类型。

| 原稿中的调用 | 选择情况 |
|---|---|
| `power(2, 3)` | int、int 重载，两项都精确匹配 |
| `power(2.0, 3.0)` | double、double 重载，两项都精确匹配 |
| `power(2, 3.0)` | 有歧义：一个重载第一项更好，另一个第二项更好 |
| `power(2.0, 3)` | 同理，有歧义 |

这里讨论的是**原稿签名**。整理版将两个指数都改成 int，`power(2.0, 3)` 就能明确选 double 底数的版本。

仅改变返回类型不能构成重载，例如同时声明 `int f(int);` 和 `double f(int);` 不合法。重载规则可查 [Microsoft C++ 文档](https://learn.microsoft.com/en-us/cpp/cpp/function-overloading?view=msvc-170)。

### 为什么 double 指数不能直接 while(y--)？

若 y 为 2.5，每次判断用到的值依次是：

```text
2.5 → 1.5 → 0.5 → -0.5 → -1.5 → ……
```

非零转为 bool 都是真，不是“只有正数才是真”。这个过程无法正常按减 1 到达 0，也就不能实现“乘 2.5 次”。不能因为函数返回 double，就认为算法支持任意小数次幂。

原整数版本遇到负指数同样不适合这种计数循环：例如底数 2、指数 -1，会不断向更负的方向走，且可能发生有符号整数溢出；不能期待它算出 0.5。原稿底数为 1 时提前返回，是另一个特殊路径。

整理版明确约定：**底数可以是整数或小数，指数必须是非负整数**。`power(1.5, 2)` 就是 `1.5 × 1.5`。负指数用 `throw invalid_argument(...)` 拒绝；这里的 throw 表示报告无效输入，异常机制暂作补充，不要求本轮掌握。

仍要注意：int 形参不等于编译器绝对禁止传小数，浮点数可能隐式转换并截去小数部分。调用时应传整数指数，不能用 `power(4.0, 0.5)` 期待开平方。任意实数指数需另学 `<cmath>` 中的 `std::pow` 及其定义域、精度规则。

本例每次调用做 y 次乘法，时间 O(y)、额外空间 O(1)，还不是快速幂。long long 也有上限，整理版没有实现整数溢出检查。对于 y=0，程序返回 1；`power(0, 0)` 也按这个算法约定返回 1，不用它概括所有数学场景中的 0⁰。

## 6. void：没有返回值，也能执行操作

原稿的 swap 返回 void，却会修改两个变量，显然不是“什么都没有做”。

```cpp
void printIfPositive(int x) {
    if (x <= 0) return; // 可以提前结束，但不携带一个数值结果。
    cout << x << '\n';
} // void 函数也可以直接执行到末尾。
```

通常用 `return;` 结束 void 函数，不能写 `return 3;`；也不能用 `int result = swap(a, b);` 接收一个不存在的数值返回结果。[标准规则：void 与 return](https://eel.is/c++draft/stmt.return)

## 7. 引用形参为什么能交换外面的变量？

```cpp
void swap(int& x, int& y) {
    int temp = x;
    x = y;
    y = temp;
}
```

调用 `swap(a, b)` 时，x 绑定 a，y 绑定 b。在本次调用中，x 是 a 的另一个名字，y 是 b 的另一个名字。引用不是两个独立的整数副本。[标准规则：引用绑定](https://eel.is/c++draft/dcl.init.ref)

初始 `a=1, b=2`：

| 执行语句 | a（也就是 x） | b（也就是 y） | temp |
|---|---:|---:|---:|
| 开始调用 | 1 | 2 | 尚未创建 |
| `int temp = x;` | 1 | 2 | 1 |
| `x = y;` | 2 | 2 | 1 |
| `y = temp;` | 2 | 1 | 1 |
| 返回调用处 | 2 | 1 | 局部 temp 生命周期结束 |

如果去掉两个 &，交换的是局部副本，a、b 仍为 1、2。临时变量则保留原来的 a，避免 `x=y` 后丢失旧值。

`int& x` 中的 & 用于声明引用；表达式 `&a` 才表示取 a 的地址。可通过“别名”理解引用，不必把它理解成代码里一个能随意换指向的指针。普通 `int&` 不能绑定字面量 1，所以 `swap(1, 2)` 不符合这个函数的参数要求。

这里交换的是“两个变量的值”，不是“两个函数值”。原稿的自定义 swap 是正确的教学实现；实际写题也可以使用 `<utility>` 中的 `std::swap(a, b)`。

## 8. string / vector 到底怎样传参？

以调用时已有的 `vector<int> numbers`、`string text` 为例：

| 形参写法 | 是否复制整个容器 | 能否通过形参改调用者对象 | 适合的需求 |
|---|---|---|---|
| `vector<int> vec` / `string str` | 通常复制构造出副本 | 不能，修改的是副本 | 明确需要独立副本 |
| `vector<int>& vec` / `string& str` | 不复制整个容器 | 可以 | 修改原对象 |
| `const vector<int>& vec` / `const string& str` | 不复制整个容器 | 不能通过这个形参修改 | 只读访问 |

按值传入已有容器变量，不能笼统描述成“先创建空组，再赋值”。**初始化、复制构造、赋值是不同操作**；临时对象还可能涉及移动或省略复制，因此也不能说每次按值传参都必然完整复制。当前先记住普通已有变量的情形即可。

复制包含 n 个元素的容器通常需要 O(n) 的工作；引用避免的是这次整容器复制，不保证函数内部的操作都变成 O(1)。小的 int、double 等一般按值传；需要修改调用者时才用可写引用。需要独立副本时，按值传本身就符合需求，不是错误写法。

整理版新增的演示行为如下，**这些操作并非原稿声明已经实现的功能**：

```text
numbers 初始：                 {1, 2}
changeCopy(numbers) 后：       {1, 2}       // 副本里追加 99，原对象没改。
forwardVector(numbers) 后：    {1, 2, 99}   // 引用修改原对象。
text 初始：                    "hello"
forwardString(text) 后：       "hello!"
showVector / showString：      用 const & 只读输出。
```

## 9. 函数声明、定义、调用与放置位置

| 写法 | 属于什么 | 做了什么 |
|---|---|---|
| `void forwardString(string& str);` | 声明 | 告诉编译器名称、参数和返回类型 |
| `void forwardString(string& str) { str += '!'; }` | 定义 | 给出函数体 |
| `forwardString(text);` | 调用 | 运行该函数 |

原稿 main 末尾的两个 `void forward...(...);` 是**块作用域中的函数声明**，语法合法。虽然写在 `return 0;` 后面，也不能说它们是“因为运行不到而语法错误”。声明不执行函数体；它们又没有被调用，所以原稿也没有因缺少函数定义而产生链接错误。

为了便于阅读、让前面的调用能看到声明，常用结构是：

```text
头文件
函数声明（分号结尾，默认参数在这里写）
main（调用函数）
函数定义（带函数体，不重复默认参数）
```

也可以把完整函数定义放在 main 前面，原稿 power 和 swap 就采用了这种顺序。普通函数不能在 main 内再嵌套定义一个带函数体的普通函数；**允许局部声明，不等于允许局部定义**。

## 10. 完整原稿与整理版

### 原稿：包括原注释，逐字节另存

- 来源：`D:\CPPs\.vscode\function.cpp`，未修改。
- [原始源码副本](原始/function.cpp)
- SHA-256：`24F3CEECB95502B3F20129A849F65E9610E24949BAC7B38B65C567885D80D8B7`
- 本地实际输出只有 `2   1`；第一行调用 power 的返回值未输出。

```cpp
#include <iostream>
#include <vector>
#include <string>

using namespace std;
long long power(int x, int y) { //形式参数parameter
    if ( x == 1) return 1; //return的作用：返回+直接结束函数
    long long res = 1; //可以给形参赋一个默认值，若无调用则按默认值输入
    while(y--) {
        res *= x;
    }
    return res;//return不一定放在最后返回
}
double power(double x, double y) { //函数重载
    double res = 1; //c++会根据参数信息智能判断
    while(y--) {
        res *= x;
    }
    return res;
}

//void(空函数)不需要return

//一个很常用的函数swap(将两个函数值进行交换)
void swap(int &x, int &y) {  // &的作用是让x,y代表下面的变量
    int temp = x;
    x = y;
    y = temp;
}
int main() {
    power(2, 3);  //实际参数argument

    int a = 1, b = 2;
    swap(a, b);
    cout << a << "   " << b << endl;
    return 0;


//!!!性能方面：对于非基础类型（string vector），若不加&则相当于
//新建立一个空组，再将实参赋值给形参，性能低效，非必要使用&使其指向同一个内存

//例如
void forwardVector(vector<int> &vec);
void forwardString(string &str);

} 
```

### 整理版：可单独编译运行

[打开整理版源码](function函数基础_整理版.cpp)

改动对应关系：保留 power 与 swap 示例；指数统一为 int，并拒绝负值；声明处演示默认参数；显式输出返回值；保留 forwardVector/forwardString 名字并新增演示函数体；增加按值副本、可写引用、const 只读引用对照。整理版的函数体放在 main 外，声明放在 main 前。

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// 声明：先告诉编译器如何调用；默认参数只在这里写一次。
// 本例只计算非负整数次幂；调用者还需保证中间结果和结果在类型范围内。
long long power(int x, int y = 2);
double power(double x, int y = 2);
void swap(int& x, int& y);
void changeCopy(vector<int> vec);
void forwardVector(vector<int>& vec);
void forwardString(string& str);
void showVector(const vector<int>& vec);
void showString(const string& str);

int main() {
    cout << power(2, 3) << '\n';     // 8：整数底数、整数指数。
    cout << power(3) << '\n';        // 9：省略 y，使用默认值 2。
    cout << power(1.5, 2) << '\n';   // 2.25：选择 double 底数的重载。
    cout << power(2, 0) << '\n';     // 1：零次幂不进入循环。

    int a = 1, b = 2;
    swap(a, b);
    cout << a << "   " << b << '\n';

    vector<int> numbers = {1, 2};
    string text = "hello";
    changeCopy(numbers);             // 改的是副本，numbers 仍为 {1, 2}。
    showVector(numbers);
    forwardVector(numbers);          // 以下两种修改行为是本整理版新增的教学示例。
    forwardString(text);
    showVector(numbers);
    showString(text);
    return 0;
}

long long power(int x, int y) {
    if (y < 0) {
        throw invalid_argument("exponent must be nonnegative");
    }
    long long res = 1;
    for (int i = 0; i < y; ++i) {
        res *= x;
    }
    return res;
}

double power(double x, int y) {
    if (y < 0) {
        throw invalid_argument("exponent must be nonnegative");
    }
    double res = 1;
    for (int i = 0; i < y; ++i) {
        res *= x;
    }
    return res;
}

void swap(int& x, int& y) {
    int temp = x;
    x = y;
    y = temp;
}

void changeCopy(vector<int> vec) {
    vec.push_back(99);                // 只修改按值传入的副本。
}

void forwardVector(vector<int>& vec) {
    vec.push_back(99);                // 通过引用修改调用者的 vector。
}

void forwardString(string& str) {
    str += '!';                      // 通过引用修改调用者的 string。
}

void showVector(const vector<int>& vec) {
    for (int value : vec) {
        cout << value << ' ';
    }
    cout << '\n';
}

void showString(const string& str) {
    cout << str << '\n';             // 只读，不复制整个字符串。
}
```

输出（vector 两行的行末各有一个空格）：

```text
8
9
2.25
1
2   1
1 2 
1 2 99 
hello!
```

## 11. 本地验证记录与学习状态

2026-10-18 使用 G++、C++17，开启 `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`：

- 原稿和整理版均编译通过，无警告；核对两份实际输出。
- 断言检查整数与小数底数、默认参数、零指数、零底数、负底数奇偶次幂；两种重载均拒绝负指数。
- 检查交换与同一变量自交换、按值传参不改变原容器、引用追加与空容器、空字符串修改、const 容器的只读输出；编译期检查两种 power 的返回类型。
- 四个独立错误示例按预期编译失败：原重载混合 int/double 调用、仅返回类型不同、通过 const 容器引用 push_back、普通声明中默认参数后还有无默认值参数。
- 核对源文件与原始副本 SHA-256 一致、笔记完整代码块与对应源码一致、相关新增链接和进度 JSON 可解析。

原稿的小数指数、负指数危险循环仅分析条件变化，未实际运行；未测试超范围乘方。未在 Code Runner 或 Obsidian 阅读视图、手机端验排。助手编译和断言通过不代表你已独立掌握，本轮记为**已接触，待独立练习**。

### 留给下一次的三个小练习

1. 不运行代码，解释 `power(2, 0)` 为什么得到 1，以及 `power(2, 3);` 为什么不输出 8。
2. 自己写 `void addOne(int& x)`，对比去掉 & 后，调用者变量是否变化。
3. 把已学的回文判断封装成 `bool isPalindrome(const string& s)`，说明为什么选择 const 引用。用空串、单字符、回文、非回文分别检查。

相关入口：[C++ 索引](../../README.md) · [长期字典](../../C++字典（呕心沥血版）.md) · [易错点](../../深坑！.md) · [string 学习笔记](../10月15日/string字符串基础与常用函数.md)
