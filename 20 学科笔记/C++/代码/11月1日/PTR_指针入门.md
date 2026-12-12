---
tags: [学科笔记, Cpp, 指针, 内存]
cssclasses: [cpp-learning-note]
日期: 2026-11-01
来源代码: D:\CPPs\PTR.cpp
类型: 源码学习笔记
状态: 已接触，已整理，待独立复写
---

# PTR 指针入门：地址、解引用与数组

> [!info] 本次范围
> 按你的原稿顺序整理：内存地址 → 指针定义 → void* → 解引用 → 引用与空指针 → 数组偏移 → vector 的箭头运算符。以 C++17 验证，核心取地址与解引用也适用于 C；`nullptr`、引用、vector 和这里的 `static_cast` 写法属于 C++。
> [原稿](原始/PTR.cpp)逐字节保存，[整理版](PTR_整理版.cpp)另存，源文件不改。状态仅记“已接触”，不据助手验证判断独立掌握。

## 1. 先订正三个重点

1. **把片段组成能运行的程序**：原稿前部的 `return 0;` 会让后面的语句在运行时无法到达，但编译器仍会检查后面的代码；同一作用域重复定义 `i/ptr/p/x` 仍然报错。整理版使用不同变量名，统一在末尾返回。
2. **纠正类型理解**：指针保存地址，但指针类型不是无符号整数；不同指针类型不能随意互换后读取。`void*` 可以保存对象地址，读取前要恢复与真实对象匹配的类型。
3. **收紧偏移边界**：不能把独立的 `x` 和 `y` 当数组。即使打印出相邻地址，`*(&x + 1)` 也不能作为访问 `y` 的合法方法；用真实数组演示偏移。

原稿的 `int x; cout << &x;` **只取地址，没有读取 x 的值**，这一点本身合法；不能把“取地址”误判为未初始化读取。后面的重定义才是这个整体文件的编译问题之一。

## 2. 一句话理解：用地址找到原来的对象

把变量想成带编号的储物格：变量存东西，地址是格子的编号，指针变量保存那个编号。通过编号找到格子并读写，就是**解引用**。这个类比用于理解，不代表 C++ 把地址规定为普通整数。

| 写法 | 本例中的类型 | 含义 |
|---|---|---|
| `var` | `int` | 普通变量，保存整数 |
| `&var` | `int*` | 取 var 的地址 |
| `int* ptr = &var;` | ptr 为 `int*` | 定义指向 int 的指针并初始化 |
| `ptr` | `int*` | 指针保存的地址 |
| `*ptr` | 表达式类型为 `int` | 访问 ptr 指向的 int 对象，可用于读写 |
| `&ptr` | `int**` | 指针变量自身的地址，先认识即可 |

`int* ptr` 中的 `*` 属于声明，表示 ptr 是指针；表达式 `*ptr` 中的 `*` 是解引用运算符。`&var` 是取地址，`int& ref = var` 的 `&` 则表示引用声明，要看出现的位置。

> [!warning] 声明小坑
> `int* a, b;` 只把 a 声明成指针，b 仍是 int。入门时每行单独声明一个变量更清楚。

`cout << &x` 可以直接显示本次运行的地址表示。原稿强转为 `unsigned long long` 只是想换一种显示方式，**不是定义指针所必需的步骤**；该整数类型不保证在所有平台容纳指针。本笔记不再保留这个强转。实际地址、显示格式和类型大小不应写死。

## 3. 通过指针改值，没有复制一份变量

![[assets/PTR_地址与解引用.svg]]

当 `ptr == &var` 时，`*ptr = 2` 直接把 var 改为 2；再写 `var = 3`，读取 `*ptr` 就得到 3。原稿写的“双向改变”可改记为：**两种表达式访问同一个对象**，没有两份数据互相同步。

区分两种赋值：`ptr = &other` 改变“指向谁”；`*ptr = 2` 改变“目标中的值”。指针本身也是变量，所以它也有自己的地址 `&ptr`。

## 4. void*：保存对象地址，但不提供读取类型

从 `int*` 或 `double*` 到 `void*` 的转换可以隐式进行；反向转换在 C++ 中需要显式写出类型，例如整理版的 `static_cast<int*>(raw)`。

| 操作 | 判断 |
|---|---|
| `void* raw = &var;` | 合法，保存 int 对象的地址 |
| `*raw` | 不能直接用于读取对象值，void 没有提供对象类型 |
| `static_cast<int*>(raw)` | 当 raw 原本来自当前有效 int 对象地址时，可恢复并读取 |
| raw 指向 double，却强转为 int* 后读取 | 不会把 double 的数值变为 int；这种错误类型访问不合法 |
| `raw + 1` | 标准 C++ 不支持 void* 算术，void 没有可用的元素大小 |

“万能指针”只适合作为“能保存不同对象类型地址”的入门简称。**强转能写出来，不等于能安全解引用**；还必须满足对象类型、有效期等要求。见 [C++ 草案：对象指针到 void*](https://eel.is/c++draft/conv.ptr) 与 [void* 的显式恢复规则](https://eel.is/c++draft/expr.static.cast)。

## 5. 引用与空指针：有联系，但不能混为一谈

| 对比 | 指针 `int* ptr = &var` | 引用 `int& ref = var` |
|---|---|---|
| 直觉 | 保存 var 的地址 | 给 var 另起一个名字 |
| 修改 var | `*ptr = 4` | `ref = 4` |
| 是否可改指向/绑定 | 指针可改为其他有效地址 | 初始化后不能重新绑定 |
| 是否可表示“没有对象” | 用 nullptr | 有效引用需要绑定对象 |

`ref = other` 是把 other 的值赋给当前绑定对象，不是给 ref 换绑定对象。引用也不能让原对象永远存在；对象失效后再访问同样有问题。

空指针优先写 `int* empty = nullptr;`（C++11 起）。`NULL` 是历史宏，整数常量 0 也可以转换为空指针，但“空指针”不应记成“对象里存了一个数值0”或“所有位一定为0”。`nullptr` 不是普通 int。

> [!warning] 判断非空只是第一步
> `if (ptr != nullptr)` 可排除空指针，但不能证明目标仍活着、类型正确或下标有效。未初始化指针、悬空指针、越界指针也不能随意解引用。本次先掌握有效局部对象和数组，不扩展动态内存。

## 6. 指针加一：移动一个元素

![[assets/PTR_数组偏移与边界.svg]]

数组保证元素连续。对 `int*` 加一，移动一个 int 元素的距离；图里假设 int 占4字节仅用于说明，本机大小由 `sizeof(int)` 核对，不能认为所有平台都固定为4。

本例首元素指针满足 `arrPtr[i]` 与 `*(arrPtr + i)` 等价。对5元素数组，从首指针出发可形成 `arr + 0` 至 `arr + 5`；只有前5个位置有元素可访问。尾后指针 `arr + 5` 可用作循环终点，也可以与同数组首指针相减得到元素个数5，**不能读取 `*(arr + 5)` 或 `arr[5]`**。`arr + 6` 的运算本身就越出允许范围，不是等读取才出问题。

即使是单个 int 对象，也可形成其尾后指针 `&x + 1`，但不能解引用。这不授予访问其他独立变量的权限。依据见 [C++ 草案：指针加减的同数组边界](https://eel.is/c++draft/expr.add)。

### 数组常能转成指针，但数组本身不是指针

`int* arrPtr = arr` 中，arr 在这里转换为指向首元素的 `int*`，等价于 `&arr[0]`。注意：

| 表达式 | 本例中的含义 |
|---|---|
| `sizeof(arr)` | 整个数组占用 `5 * sizeof(int)` 字节 |
| `sizeof(arrPtr)` | 一个指针变量占用的字节数 |
| `&arr` | 整个数组的地址，类型为 `int (*)[5]`；不是 int* |

这里仅用这些区别纠正“数组就是指针”，暂不展开数组指针声明。

## 7. ->：通过对象指针访问成员

![[assets/PTR_vector对象与元素.svg]]

原稿的 `vector<int>* ptr = &vec; ptr->push_back(2);` 思路正确。对于这里的原生对象指针，`vecPtr->push_back(2)` 等价于 `(*vecPtr).push_back(2)`：先找到 vec 对象，再调用它的成员函数。

`vecPtr` 的类型是 `vector<int>*`，`*vecPtr` 得到整个容器对象；`vec.data()` 才给出元素区首地址，其类型为 `int*`。因此“指向容器”和“指向第一个元素”不能混用。本例在 push_back 后 vec 非空，才能读取 `*elemPtr`。

后续 push_back 若触发容量重新分配，旧元素指针会失效，需要重新取得；vec 对象本身在当前作用域中仍然存在，所以指向该对象的 vecPtr 不因这次内部重新分配而改变。见 [C++ 草案：vector 插入与失效规则](https://eel.is/c++draft/vector.modifiers)。

## 8. 连续完整整理版

保留你的学习顺序，避免重复定义与提前退出；不运行原稿中的越界示范。

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 1. 取地址：地址的具体显示值由本次运行决定。
    int x = 0;
    cout << "address of x: " << &x << '\n';

    // 2. 指针保存地址，解引用访问原变量。
    int var = 1;
    int* ptr = &var;
    cout << "initial: " << *ptr << '\n';
    cout << boolalpha << "same target: " << (ptr == &var) << '\n';
    cout << "pointer itself: " << &ptr << '\n';
    *ptr = 2;
    cout << "after *ptr = 2: " << var << '\n';
    var = 3;
    cout << "after var = 3: " << *ptr << '\n';

    // 3. 引用是别名；给引用赋值会修改原变量。
    int& ref = var;
    ref = 4;
    cout << "reference: " << var << ' ' << *ptr << '\n';

    // 4. void* 保存对象地址；恢复正确类型后才读取。
    void* raw = &var;
    int* restored = static_cast<int*>(raw);
    cout << "void* round trip: " << *restored << '\n';
    double d = 1.5;
    raw = &d;
    double* restoredDouble = static_cast<double*>(raw);
    cout << "double round trip: " << *restoredDouble << '\n';

    // 5. 空指针先判断，再决定是否访问。
    int* empty = nullptr;
    if (empty == nullptr) {
        cout << "empty: nullptr\n";
    }

    // 6. 数组保证元素连续；下标从0开始。
    int arr[5] = {1, 2, 3, 4, 5};
    int* arrPtr = arr; // 此处转换为首元素指针，等价于 &arr[0]。
    cout << "array:";
    for (int i = 0; i < 5; ++i) {
        cout << ' ' << arrPtr[i];
    }
    cout << '\n';
    cout << "equivalent: " << *(arrPtr + 1) << ' ' << arrPtr[1] << '\n';
    cout << "int bytes: " << sizeof(int) << '\n';
    int* end = arr + 5; // 可以形成尾后指针，不能读取 *end。
    cout << "element count: " << end - arrPtr << '\n';

    // 7. -> 通过对象指针调用成员，等价于 (*vecPtr).push_back(2)。
    vector<int> vec;
    vector<int>* vecPtr = &vec;
    vecPtr->push_back(2);
    int* elemPtr = vec.data(); // 当前非空，此时可以读取首元素。
    cout << "vector: " << vec[0] << ' ' << *elemPtr << '\n';
    return 0;
}
```

地址两行由本次运行决定。其余关键输出依次为：

```text
initial: 1
same target: true
after *ptr = 2: 2
after var = 3: 3
reference: 4 4
void* round trip: 4
double round trip: 1.5
empty: nullptr
array: 1 2 3 4 5
equivalent: 2 2
int bytes: （本机 sizeof(int)，不是固定输出约定）
element count: 5
vector: 2 2
```

## 9. 复习自测（先不看答案）

- 在 `ptr` 仍指向 var 时，分别执行 `*ptr = 8` 与 `ptr = &x`，哪句改变 var，哪句改变指向？
- 对 `arr[5]`，`arr + 5`、`*(arr + 5)`、`arr + 6` 三者分别能否使用？为什么？
- `vecPtr` 与 `elemPtr` 分别指向什么？哪一种可能因 vector 扩容而失效？

这些是留给你独立手推的复习题，当前没有“已通过”的学习评估记录。

## 10. 记住三件事

1. `&` 取地址，指针存地址，表达式 `*ptr` 访问目标；`ptr` 与 `&ptr` 含义不同。
2. 解引用要求对象有效、类型匹配、位置合法；能强转或非空都不够。
3. 指针偏移按元素计，只在合法数组范围内使用；尾后能表示，不能读取。
