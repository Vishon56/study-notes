---
tags: [学科笔记, Cpp, lambda, 函数, STL]
cssclasses: [cpp-learning-note]
日期: 2026-10-31
来源代码: D:\CPPs\lambda_expression.cpp
类型: 源码学习笔记
状态: 已接触，已整理，待独立复写
---

# Lambda 匿名函数与捕获

> [!info] 本次学习范围
> 从你的 `lambda_expression.cpp` 出发：普通比较函数 → lambda → `find_if` → 值/引用/默认/混合捕获 → 初始化捕获。补充 `mutable` 用来澄清“值捕获不能修改”的边界。按 C++17 验证；基本 lambda 从 C++11 开始支持，初始化捕获需要 C++14。
> 原始代码逐字节备份，整理版另存；这次记录为“已接触”，独立理解与复写待验证。

## 1. 先订正原稿中的三个重点

1. **程序结构**：`sort`、`find_if` 要包含 `<algorithm>`；`int x,y,z;` 应先初始化；后面的 `int x=6;` 在同一作用域重复定义，应改成赋值或放进独立作用域。
2. **创建与调用**：`[&x]() { x=1; };` 创建了一个随后被丢弃的对象，没有执行函数体。保存成 `auto f=...;` 后调用 `f();`，或者在表达式末尾加 `()` 才执行。
3. **捕获含义与算法返回值**：`[&]` 是引用捕获；`[&, x]` 是 x 按值、其余需要捕获的变量按引用。`find_if` 返回迭代器，先判断是否等于 `end()`，再取值或使用下标。

| 原稿中的理解 | 核对与修正 |
|---|---|
| 比较函数“必须是布尔型” | 入门写 `bool` 很合适；准确说，返回结果要能按算法要求转换成真假 |
| 排序结果是 `1 3 5 7 9 2 4 6` | 原数组有两个 9；排序不会去重，应为 `1 3 5 7 9 9 2 4 6` |
| STL 函数前两个参数是范围，第三个是返回 bool 的函数 | 这是部分算法的形式，不能套到所有 STL 接口；见下方对照 |
| `find_if(...) - vec.begin()` 得下标 | 对 vector 的迭代器可这样算；未找到时结果等于 size，是尾后位置，不是有效元素下标 |
| 值捕获“无法修改函数值” | 此处 int 副本默认不能在函数体内修改；加 `mutable` 可改副本，但不会改外面的 int |
| `[=]` 捕获所有变量 | 设置默认按值捕获；不能理解成把作用域内所有变量无条件复制一遍 |
| `[&]`“相当于值捕获 x,y,z” | 应为引用捕获；修改会作用到外部原变量 |
| `[&, x]`“值捕获x，引用捕获x,y” | x 只按值；此例 y、z 按引用 |
| 大部分情况全用引用捕获 | 应按需求选择。少量变量优先显式写 `[target]`、`[&sum]`，便于看清依赖与修改 |
| `x, init;` 会输出/返回两个值 | 只是逗号表达式，不输出，也没有 return；应明确写 `cout` 或 `return` |

## 2. 一句话理解：把一小段操作当作值交给算法

你已经用过 `comparer`：把“怎样排在前面”交给 `sort`。Lambda 让这段规则可以直接写在使用处，不必另取函数名。

```text
sort：负责排序过程
比较器：只回答“a 是否应该排在 b 前面？”

find_if：负责依次查找
判断器：只回答“这个元素是否符合条件？”
```

“匿名函数”是常用叫法。更准确地说，lambda 表达式会创建一个**可调用对象（闭包对象）**；它既能保存捕获的数据，又能像函数一样调用。`auto f = ...;` 是给保存该对象的变量起名，不改变 lambda 类型本身匿名的性质。见 [C++ 草案：lambda 与闭包](https://eel.is/c++draft/expr.prim.lambda.general)。

### 结构拆解

```text
[捕获列表](参数列表) mutable -> 返回类型 { 函数体 }
                      ↑          ↑
                  可选补充    通常可省略，让编译器推导
```

下面把两个数相加；创建时不执行加法，调用时才执行。

```cpp
auto add = [](int a, int b) -> int { return a + b; };
cout << add(2, 3) << '\n'; // 5
```

| 部分 | 回答的问题 | 例子 |
|---|---|---|
| `[]` 捕获 | 从外层局部作用域带入什么？ | `[target]` |
| `()` 参数 | 每次调用时传入什么？ | `(int value)` |
| `-> 类型` | 返回值是什么类型？ | `-> bool`，此处通常能省略 |
| `{}` 函数体 | 调用时做什么？ | `return value > target;` |

见 [Microsoft Learn：lambda 结构与版本](https://learn.microsoft.com/en-us/cpp/cpp/lambda-expressions-in-cpp?view=msvc-170)。本笔记只使用 C++17 中可用的写法。

## 3. sort：从有名字的函数换成 lambda

你的规则是：**奇数在前，同为奇数或同为偶数时升序**。普通函数和 lambda 都能表达它。

```cpp
auto oddFirst = [](int a, int b) {
    bool aOdd = a % 2 != 0;
    bool bOdd = b % 2 != 0;
    if (aOdd != bOdd) return aOdd;
    return a < b;
};
int arr[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
sort(arr, arr + 9, oddFirst);
for (int value : arr) cout << value << ' ';
cout << '\n'; // 1 3 5 7 9 9 2 4 6
```

- 比较 5 和 4：奇偶不同，5 是奇数，返回 true，让 5 在前。
- 比较 9 和 3：同为奇数，判断 `9 < 3`，返回 false。
- 比较 9 和 9：返回 false，不能把 `<` 改成 `<=`。

`true` 表示 a 应排在 b 前面；`false` 不等于“一定交换”。排序过程由算法安排，不要假设固定调用顺序。比较器需要形成一致的严格弱序，至少牢记相同元素不能判为自己在前，也不能让 a、b 双向都在前。见 [C++ 草案：排序比较关系](https://eel.is/c++draft/alg.sorting)。

原稿的 `% 2 == 1` 对本例非负数正确；整理版用 `% 2 != 0`，使负奇数也能归入奇数。比如 `-3 % 2` 为 -1，不能拿它与 1 判断相等。

### 别把一个接口的形式套到全部算法

| 接口 | 第三个参数 | 回调参数/结果 |
|---|---|---|
| `sort(first, last, comp)` | 排序规则 | 两个元素，返回能判真假的结果 |
| `find_if(first, last, pred)` | 筛选条件 | 一个元素，返回能判真假的结果 |
| `find(first, last, value)` | 要找的值 | 不是回调 |
| `for_each(first, last, action)` | 对元素执行的操作 | 不要求操作返回 bool |

这里的范围都是左闭右开 `[first, last)`：`arr+9` 和 `vec.end()` 都不属于待处理元素。

## 4. find_if：捕获阈值，参数接收当前元素

这段代码找第一个大于 10 的数，只查一次并保留返回结果。

```cpp
vector<int> vec = {5, 8, 4, 3, 2, 100, 7, 1, 6};
int target = 10;
auto it = find_if(vec.begin(), vec.end(), [target](int value) {
    return value > target;
});
if (it != vec.end()) {
    cout << *it << ' ' << it - vec.begin() << '\n'; // 100 5
} else {
    cout << "not found\n";
}
```

```text
下标：  0  1  2  3  4    5  6  7  8
元素：  5  8  4  3  2  100  7  1  6
判定：  否 否 否 否 否   是 → 返回这里的迭代器

[target]：创建 lambda 时保存阈值 10
(value)：算法每次调用时传入当前元素
```

**捕获不是调用传参**：target 是这份判断规则保存的外部数据，value 是每次检查的对象。`find_if` 返回第一个匹配位置，失败则返回传入的 last。见 [C++ 草案：find_if 返回值](https://eel.is/c++draft/alg.find)。

`it - vec.begin()` 用于本例 vector；list 等迭代器不支持减法，可用 `<iterator>` 的 `std::distance` 求距离。即使能相减，也要先判断是否找到；不能解引用 `end()`，也不能访问 `vec[vec.size()]`。

## 5. 创建、保存、调用，是不同的动作

下面的 x 在创建时仍为 6，调用后才变成 1。

```cpp
int x = 6;
auto setOne = [&x]() { x = 1; }; // 创建并保存，尚未执行函数体
cout << x << '\n';              // 6
setOne();                       // 调用
cout << x << '\n';              // 1
```

原稿的 `[&x]() { x=1; };` 没有保存，也没有调用，语句结束时临时对象就被丢弃了。想立即调用可以写 `[&x]() { x=1; }();`。交给 `sort` 或 `find_if` 时，不在末尾加这对调用括号，算法会在内部调用它。

## 6. 捕获速查：副本还是原变量？

以下讨论的是本稿中的普通局部 int 变量。

| 写法 | 含义 | 函数体内修改的效果 |
|---|---|---|
| `[]` | 不捕获外部局部变量 | 仍能用参数和自身局部变量；全局/静态变量不依靠这种捕获 |
| `[x]` | 保存 x 的值副本 | 默认不能修改这个 int 副本 |
| `[&x]` | 引用外面的 x | 修改外部 x |
| `[=]` | 需要隐式捕获时默认按值 | 普通 int 副本默认只读 |
| `[&]` | 需要隐式捕获时默认按引用 | 修改外部原变量 |
| `[&, x]` | x 按值，其余需要捕获的变量按引用 | x 副本默认只读，外部 y/z 可改 |
| `[=, &x]` | x 按引用，其余需要捕获的变量按值 | 外部 x 可改，其余 int 副本默认只读 |

默认捕获的意思是给编译器一个默认方式，不是无条件捕获所有局部变量。具体规则见 [C++ 草案：捕获](https://eel.is/c++draft/expr.prim.lambda.capture)。

### 值捕获保存创建时的值

```cpp
int x = 6;
auto copy = [x]() { return x; };
auto reference = [&x]() { return x; };
x = 10;
cout << copy() << ' ' << reference() << '\n'; // 6 10
```

```text
时间                  外部 x    copy 保存的值    reference 访问的对象
创建两个 lambda 时       6           6             外部 x
外部 x = 10 后          10           6             外部 x
调用返回值                          6               10
```

### mutable：允许改副本，原变量不变

```cpp
int x = 6;
auto counter = [x]() mutable { return ++x; };
cout << counter() << '\n'; // 7
cout << counter() << '\n'; // 8，同一对象的副本状态被保留
cout << x << '\n';         // 6，外部变量没有变化
```

`mutable` 改变的是这个 lambda 的调用方式限制，没有把按值捕获变成按引用。普通 lambda 的调用运算符默认是 const，`mutable` 取消这一限制。见 [C++ 草案：闭包类型](https://eel.is/c++draft/expr.prim.lambda.closure)。

> [!warning] 引用捕获的有效期
> `[&x]` 不会延长外部 x 的生命。不要把引用局部变量的 lambda 带出该局部变量的生存范围后再调用。本稿中的调用均在 main 内、变量仍有效时完成。也不要把 `[&]` 当作不必考虑含义的默认答案。

## 7. 混合捕获与初始化捕获

### [&, x]：x 用旧副本，y/z 改外部原件

```cpp
int x = 6, y = 0, z = 0;
auto mixed = [&, x]() {
    y = z = 1;
    return x;
};
x = 9;
cout << mixed() << '\n';                 // 6
cout << x << ' ' << y << ' ' << z << '\n'; // 9 1 1
```

原稿函数体只有 `x;`，它不输出、不修改 x；这里只用 `return x;` 让捕获结果可观察。

### 初始化捕获：创建时计算并保存新名字

```cpp
int x = 6;
auto calc = [x, init = x * x]() { return x + init; };
x = 9;
cout << calc() << ' ' << x << '\n'; // 42 9
```

创建时用外部 x=6 计算出 init=36，闭包保存 x=6 与 init=36；之后外部 x 变成 9，已保存的数据不会随之重算。`init` 是 lambda 内部可用的新名字，不会因此在外层创建同名变量。原稿将多个演示拼在同一个 main 中，所以末尾要写 `x=6;`，不能再次写 `int x=6;`。

## 8. 完整可运行整理版

保留原稿的学习顺序；补上初始化、实际调用和输出，查找失败时输出说明。对应文件：[lambda_expression_整理版.cpp](lambda_expression_整理版.cpp)。

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// 奇数在前，同类升序；!= 0 也适用于负奇数。
bool comparer(int a, int b) {
    const bool aOdd = a % 2 != 0;
    const bool bOdd = b % 2 != 0;
    if (aOdd != bOdd) {
        return aOdd;
    }
    return a < b;
}

int main() {
    int arr[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
    sort(arr, arr + 9, comparer);
    cout << "named:";
    for (int value : arr) cout << ' ' << value;
    cout << '\n';

    // 重新使用原序列，演示同一规则的 lambda 写法。
    int arr2[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
    sort(arr2, arr2 + 9, [](int a, int b) {
        const bool aOdd = a % 2 != 0;
        const bool bOdd = b % 2 != 0;
        if (aOdd != bOdd) return aOdd;
        return a < b;
    });
    cout << "lambda:";
    for (int value : arr2) cout << ' ' << value;
    cout << '\n';

    vector<int> vec = {5, 8, 4, 3, 2, 100, 7, 1, 6};
    int target = 10;
    auto it = find_if(vec.begin(), vec.end(), [target](int value) {
        return value > target;
    });
    if (it != vec.end()) {
        cout << "found: " << *it << ", index: " << it - vec.begin() << '\n';
    } else {
        cout << "not found\n";
    }

    // 捕获发生在创建时；函数体在调用时执行。
    int x = 6;
    auto byValue = [x]() { return x; };
    auto byReference = [&x]() { return x; };
    x = 10;
    cout << "capture: " << byValue() << ' ' << byReference() << '\n';

    auto changeCopy = [x]() mutable { return ++x; };
    cout << "mutable: " << changeCopy() << ' ' << x << '\n';
    auto changeOriginal = [&x]() { x = 1; };
    changeOriginal();
    cout << "reference: " << x << '\n';

    // 默认捕获只针对需要捕获的外部局部变量。
    int y = 2, z = 3;
    auto allValue = [=]() { return x + y + z; };
    auto allReference = [&]() { x = y = z = 1; };
    allReference();
    cout << "defaults: " << allValue() << ' ' << x << ' ' << y << ' ' << z << '\n';

    x = 6;
    y = z = 0;
    auto mixed = [&, x]() {
        y = z = 1;
        return x;
    };
    x = 9;
    cout << "mixed: " << mixed() << ' ' << x << ' ' << y << ' ' << z << '\n';

    x = 6;
    auto initialized = [x, init = x * x]() { return x + init; };
    x = 9;
    cout << "init: " << initialized() << ' ' << x << '\n';
}
```

预期输出：

```text
named: 1 3 5 7 9 9 2 4 6
lambda: 1 3 5 7 9 9 2 4 6
found: 100, index: 5
capture: 6 10
mutable: 11 10
reference: 1
defaults: 6 1 1 1
mixed: 6 9 1 1
init: 42 9
```

## 9. 原始代码（原样保留）

来源：[D:\CPPs\lambda_expression.cpp](D:/CPPs/lambda_expression.cpp)。字节一致的备份：[原始/lambda_expression.cpp](原始/lambda_expression.cpp)。以下折叠块保留原稿中的注释及问题，不作为可直接运行的版本。

> [!note]- 展开原始源码（未修正）
> ```cpp
> #include <iostream>
> #include <vector>
> 
> using namespace std;
>  //先介绍sort函数（从小到大排序）
>     //sort(开始，结束,自定义（函数）)
>     //关于第三个“自定义”的介绍
>     //必须是布尔型
> //例如
> 
> bool comparer(int a, int b) {
>     if (a % 2 != b % 2) {
>         return a % 2 == 1;  // 奇偶不同：奇数在前
>     }
>     return a < b;          // 奇偶相同：升序
> }
> 
> int main() {
>     int arr[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
>     sort(arr, arr + 9, comparer);
> 
>     // 1 3 5 7 9 2 4 6
>     
> 
>     //关于匿名函数
>     sort(arr, arr + 9, [](int a, int b) {
>         if (a % 2 != b % 2) {
>             return a % 2 == 1;  // 奇偶不同：奇数在前
>         }
>         return a < b;
>     });
> 
>     //发散：STL类型的函数括号中的前两个值，一般都是起始和结束，第三个为一个函数，接受bool
>     //下面实例可以阐述匿名函数的好处，可以将外界变量传入函数内部
>     vector<int> vec = {5, 8, 4, 3, 2, 100, 7, 1, 6};
>     int target = 10;
>     find_if(vec.begin(), vec.end(), [target](int x) { //方括号 --> 捕获
>         return x > target;
>     });
>     // find_if返回的是迭代器，需要减去起始迭代器或者数组的起始地址才能得到下标
>     int index = find_if(vec.begin(), vec.end(), [target](int x) { //方括号 --> 捕获
>         return x > target;
>     }) - vec.begin();
> 
>     //捕获
> 
>     //1.值捕获,无法修改函数值
> 
> int x,y,z;
> [x]() {
>         x;
>         //x = 1; // 错误
>     };
>     [&x]() {
>         x;
>         x = 1; //正确，引用捕获
>     };
> 
> 
> [=]() {
>     x, y, z; //相当于值捕获x, y, z
> };
> 
> [&]() {
>     x = y = z = 1; //相当于值捕获x, y, z
> };
> 
> //混合使用案例 
> 
> [&, x]() {
>     x;
>     y = z = 1; // 相当于值捕获x,引用捕获x, y
> };
> 
> // 大部分情况下全局采用引用捕获即可
> 
> // 初始化捕获
> 
> int x = 6;
> [x, init = x * x] () {
>     x, init;
> };
> }
> ```

## 10. 隔天独立复习

先不看答案，每次做一题即可：

1. 把“值捕获与引用捕获”示例中的 `x=10` 改成 `x=20`，预测两次返回值，并解释捕获和调用分别发生在什么时候。
2. 将查找条件改为 `value > 100`，解释为什么不能直接访问返回位置；自己写出失败分支。
3. 不看原稿写出“偶数在前、同类降序”的 lambda；说明为什么比较器不能用 `>=`。

> [!tip] 这次只记三件事
> `[]` 管外部依赖，`()` 管调用参数；创建对象与执行函数体分开看。
> 值捕获保存副本，引用捕获访问原变量；`mutable` 只允许修改副本。
> 算法决定如何调用规则；`find_if` 的结果先判断 `end()` 再使用。

关联：[函数基础与参数传递](../10月18日/function函数基础与参数传递.md) · [C++ 索引](../../README.md) · [C++ 字典](../../C++字典（呕心沥血版）.md) · [易错点](../../深坑！.md)。

验证范围：9 段教学代码均以 C++17 严格警告编译（-Wall -Wextra -Wpedantic -Werror）并核对输出；另验 8 组排序、6 组查找边界及 -3～3 比较关系（自身、双向、传递与等价传递）。原稿只做编译诊断，未运行；原稿备份与结束前源文件 SHA-256 一致，助手未回写源文件。验证记录在 `D:\Obsidian\tmp\lambda-notes-2026-10-31\verification.json`。未实测原生 Obsidian/手机渲染，不代表已独立掌握。
