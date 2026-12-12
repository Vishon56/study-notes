---
tags: [学科笔记, Cpp, tuple, Lambda, 引用, STL]
cssclasses: [cpp-learning-note]
日期: 2026-11-02
来源代码: D:\CPPs\B3679.cpp
类型: 题目学习笔记
状态: 已接触并讲解，待独立复写
---

# B3679 Zone Selection：两种选最远密码机的写法

> [!info] 原稿与整理版分开
> [原始 B3679.cpp](原始/B3679.cpp) 按字节保留，D:\CPPs\B3679.cpp 不回写。原稿启用法2，法1保留在注释中；当前缺少while循环的结束花括号，原样保留这一状态。两种完整整理版分别另存，下面各展示一次。
> 本轮是代码讲解与助手整理，不据编译或测试推断独立掌握；线上提交/AC未确认。

## 1. 先明确三处修改

1. **恢复循环边界**：原稿把while结束的 `}` 一并注释了；两版均把输出放在处理完全部T个出生点之后。法2不用旧的maxDis、withSurvivor，整理版移除这两项残留。
2. **法1让零距离也参与更新**：maxDis从-1开始；距离平方用整数乘法，不开根号。未调用的disstance函数不纳入整理版，其int返回值会截断实数距离，但并不影响原稿当前的实际比较路径。
3. **显式依赖与只读引用**：补 `<tuple>`；比较器用const TIIB&，结构化绑定用清晰字段名。原稿依赖间接包含不等于必然编译失败；显式包含对应头文件是可移植性建议。

## 2. 题意：每个监管者出生点独立测试一次

地图有n台密码机，输入顺序就是编号。求生者选择的机器标为出生密码机。对每一个监管者可能的出生点，找离它最远的机器；并列时仅封禁编号最小的一台。如果封禁的是出生密码机，答案加1。

**计数对象是监管者出生点**，不是不同的被封禁机器。两个出生点封禁同一台出生密码机，也要加两次；多个求生者选同一台机器，仅标为true，不重复增加该机器的权重。

![[assets/B3679_游戏规则与并列封禁.svg]]

图直接使用题目样例：A=(3,0)到四台机器的距离平方为16、10、1、13，封禁1号，+1；B=(0,0)时为1、1、4、4，3号先出现，封禁3号，+0。总答案1。图中青圈是出生机器，橙菱形是监管者，红斜线是封禁。

## 3. 共同数据结构与读入

`using TIIB = tuple<int,int,bool>` 给类型起别名，不创建对象。`vector<TIIB> pas(n)` 创建n条记录；每条按顺序保存x、y、是否有求生者，bool初始为false。

输入时 `auto& [x,y,hasSurvivor]` 直接绑定当前tuple的字段。求生者坐标与机器坐标都相等时，将该条记录的bool置true并结束本次查找。这些名字可以不同，关联由实际绑定对象和字段位置决定。

| 表达式 | 本题含义 |
|---|---|
| pas[i] | 第i+1台机器的完整记录 |
| get<0>(pas[i]) | 横坐标，int字段 |
| get<1>(pas[i]) | 纵坐标，int字段 |
| get<2>(pas[i]) | 出生标记，bool字段 |

get的编号从0开始。它并非固定返回bool，返回什么由该位置字段的类型决定；对可修改tuple的左值，get<2>保留bool引用，用于 `+=` 时读取该bool并转成0或1。

## 4. 法1：手写扫描，保存最大距离和对应标记

固定本轮监管者坐标(xi,yi)，顺序扫描全部机器。maxDis保存目前最大距离平方，withSurvivor保存同一台机器的出生标记；发现更远的机器时，两者一起更新。相等时不更新，所以保留较小编号。

比较距离只需比较平方：

$$d^2=(x-x_i)^2+(y-y_i)^2$$

平方根在非负范围严格递增，因此不影响远近顺序。按坐标绝对值不超过1000估算，两维差各不超过2000，距离平方最多8,000,000，本机32位int足够。

零距离反例：n=k=T=1，机器、求生者、监管者都位于(1,1)。唯一机器仍会被封禁，答案应为1；maxDis=0且使用严格大于会漏掉它，改-1后第一条记录一定参与更新。

### 法1完整整理代码

```cpp
#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

using TIIB = tuple<int, int, bool>;

int main() {
    int n, k, t;
    cin >> n >> k >> t;

    vector<TIIB> pas(n); // 每条记录：x、y、是否为出生密码机，bool初始为false。
    for (auto& [x, y, hasSurvivor] : pas) {
        cin >> x >> y;
    }

    while (k--) {
        int xi, yi;
        cin >> xi >> yi;
        for (auto& [x, y, hasSurvivor] : pas) {
            if (x == xi && y == yi) {
                hasSurvivor = true; // 引用绑定，直接写回原记录。
                break;
            }
        }
    }

    int cnt = 0;
    while (t--) {
        int xi, yi;
        cin >> xi >> yi;

        int maxDis = -1; // 距离平方可能为0；确保第一台机器也能更新。
        bool withSurvivor = false;
        for (const auto& [x, y, hasSurvivor] : pas) {
            int dx = x - xi;
            int dy = y - yi;
            int dist = dx * dx + dy * dy;
            if (dist > maxDis) { // 相等时不换，保留编号较小的记录。
                maxDis = dist;
                withSurvivor = hasSurvivor;
            }
        }
        cnt += withSurvivor; // 本轮出生点满足条件则加1。
    }

    cout << cnt << '\n';
    return 0;
}
```

[独立源码：法1手写扫描](B3679_法1_手写扫描.cpp)

## 5. 法2：max_element找记录，get<2>读出生标记

比较器定义哪条记录更小：`return dista < distb`。算法把pas中的记录传给形参a、b，比较的是各自到本轮监管者的距离平方。遇到更远的记录就更新候选，最终返回首个最大元素的迭代器；不重排pas，所以并列保留输入中小编号。

![[assets/B3679_两法与返回值层次.svg]]

| 层次 | 结果 |
|---|---|
| max_element(pas.begin(),pas.end(),比较器) | 最远机器的位置：vector迭代器 |
| *该迭代器 | 最远机器的完整tuple记录的引用 |
| get<2>(*该迭代器) | 这条记录的第三个字段：出生标记 |
| cnt += 标记 | true加1、false加0 |

**dista、distb只在比较器中临时计算，没有存入tuple。** 因此解引用得到完整(x,y,bool)，不会得到某个distance字段。max_element在空区间返回end，不能解引用；本题n≥1，因此pas非空。

### 法2完整整理代码

```cpp
#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

using TIIB = tuple<int, int, bool>;

int main() {
    int n, k, t;
    cin >> n >> k >> t;

    vector<TIIB> pas(n); // 每条记录：x、y、是否为出生密码机，bool初始为false。
    for (auto& [x, y, hasSurvivor] : pas) {
        cin >> x >> y;
    }

    while (k--) {
        int xi, yi;
        cin >> xi >> yi;
        for (auto& [x, y, hasSurvivor] : pas) {
            if (x == xi && y == yi) {
                hasSurvivor = true; // 引用绑定，直接写回原记录。
                break;
            }
        }
    }

    int cnt = 0;
    while (t--) {
        int xi, yi;
        cin >> xi >> yi;

        cnt += get<2>(*max_element(
            pas.begin(), pas.end(),
            [&](const TIIB& a, const TIIB& b) {
                const auto& [ax, ay, hasA] = a;
                const auto& [bx, by, hasB] = b;
                int dax = ax - xi;
                int day = ay - yi;
                int dbx = bx - xi;
                int dby = by - yi;
                int dista = dax * dax + day * day;
                int distb = dbx * dbx + dby * dby;
                return dista < distb; // 定义a的距离是否小于b。
            })); // 首个最大记录 -> 完整tuple -> 第三个bool字段。
    }

    cout << cnt << '\n';
    return 0;
}
```

[独立源码：法2 max_element](B3679_法2_max_element.cpp)

## 6. 本轮问答：捕获、引用与结构化绑定

![[assets/B3679_引用捕获与结构化绑定.svg]]

### [&]到底捕获什么？

它是按引用的默认捕获方式：允许按引用捕获lambda实际需要的外层局部变量，本题实际用到xi、yi；不是无条件收集所有外部变量。a、b通过参数传入，不属于捕获列表。全局变量可直接访问，通常不需要捕获。lambda由max_element在本轮立即使用，xi、yi在此期间仍有效；不要把这个结论套到逃出作用域后才调用的引用捕获上。

### 为什么tuple可以“等于一组变量”？

`const auto& [ax,ay,hasA] = a` 是声明和初始化一组绑定名，按位置关联a的三个字段，不是给a赋一个新值。对本例可理解成分别用const int& ax关联get<0>(a)、const int& ay关联get<1>(a)、const bool& hasA关联get<2>(a)。原稿的_只是普通名字；整理版不用双下划线命名，因为含双下划线的标识符保留给实现。

### TIIB& a为什么不是取地址？main里没有a也可以吗？

声明中的&表示引用，表达式&x才是取地址。形参名不要求与实参同名；算法调用比较器时，a、b成为本次传入记录的别名，不固定对应某两个下标。使用const&只读访问原记录，避免复制；按值TIIB a也能完成本题，只是会复制tuple。tuple很小，不夸大这点性能收益。

这与把main里的vector传给 `void show(const vector<int>& v)` 同一个原理：调用show(nums)后，v引用nums，避免复制整个容器及其元素。函数写在main上方不影响调用，但必须通过传参建立与main局部对象的关联。需要修改容器时用非const引用；只读取时用const引用。

### 指针、引用和“栈区”怎样联系？

普通值形参是独立对象；指针形参保存地址副本，*p访问所指原对象；引用形参关联原对象。不能仅凭有没有&判断物理内存分配，引用也不保证实现上零存储开销。变量名能否使用由作用域决定；局部变量不会因为被指针访问就变成全局变量。C++不强制这些对象全部放在物理栈上，编译器可能使用寄存器或优化掉存储。

## 7. 两种方法的成本与验证

出生标记阶段O(nk)，监管者阶段O(nT)，合计O(nk+nT)，存储O(n)。两法都是线性扫描；max_element版表达更紧凑，手写版更方便观察状态。n、k、T最多1000，两个阶段合计约两百万条记录检查。

验证结果见 [本轮验证记录](D:/Obsidian/tmp/b3679-archive/verification.json)。两份整理版各89组、共178次运行与独立参考一致；含题目样例、零距离、并列小编号、重复监管者出生点/求生者选择、80组随机和n=k=T=1000。三次严格C++17编译通过（两解法及概念程序），额外核对迭代器、完整tuple引用和get<2>的bool引用类型。三图XML与PNG预览已核对。原稿仅编译诊断，不自动回写或提交平台。

## 8. 留下三条结论

1. 距离负责选择记录；bool负责判断所选机器是否为出生密码机。
2. max_element返回位置，*得到完整记录，get<2>访问第三个字段。
3. 声明中的&是引用，比较器用const&避免复制；并列保留首个最大，法1初始化要覆盖零距离。
