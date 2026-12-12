---
tags: [学科笔记, Cpp, pair, 排序, Lambda]
cssclasses: [cpp-learning-note]
日期: 2026-11-02
来源代码: D:\CPPs\B3680.cpp
类型: 题目学习笔记
状态: 提示后完成，待独立复写
---

# B3680 BAN-PICK：分组、排序与选人下标

> [!info] 当前原稿已经修正
> 当前 `D:\CPPs\B3680.cpp` 已将排序移出输入循环，监管者取下标2，求生者取下标5～8，写法符合题意。[原始 B3680.cpp](原始/B3680.cpp) 按字节保留，源文件未回写。[整理版](B3680_整理版.cpp) 仅整理格式、复用比较器、使用只读引用与快速输入输出。
> 下面保留聊天中的改错过程，不能把早期错误当成当前原稿仍有的问题。本轮记为提示后完成；助手编译测试不等于用户独立掌握，线上AC未确认。

## 1. 先抓住三处修改

1. **类型与分组**：姓名用string，熟练度用long long；每读到一个角色，就把整条记录追加到对应阵营。
2. **排序规则与位置**：按pair的second降序；读完所有角色后各排序一次。
3. **输出范围**：监管者跳过前2名，选1名；求生者跳过前5名，选4名。输出固定5行，不是输出所有未禁用的角色。

## 2. 题意变成下标

双方都禁用对方熟练度最高的角色，剩余角色仍按熟练度优先选择。因此只要把两个阵营分别按熟练度从高到低排序，就能直接跳过禁用区间，无需真正调用erase删除角色。

```text
监管者：熟练度从高到低
下标        0      1      2      3 ...
操作       禁用   禁用   选用    不输出
排名        1      2      3      4 ...

求生者：熟练度从高到低
下标        0  1  2  3  4 | 5  6  7  8 | 9 ...
操作        全部禁用       | 选这四名    | 不输出
排名        1  2  3  4  5 | 6  7  8  9 | 10 ...
```

| 阵营 | 被禁用的下标 | 选用的下标 | 输出数 |
|---|---|---|---|
| 监管者hunt | 0、1 | 2 | 1 |
| 求生者sur | 0～4 | 5～8 | 4 |

题目保证n≥9、m≥3，所以全部读入后这些下标一定存在。若仍处于输入循环中，容器可能还没有那么多元素，此时按最终n、m访问就可能越界。

样例中，监管者降序为 `Tiletower(3)、Yidhra(2)、Beck(1)`，选Beck。求生者降序为 `Norton(9)、Eli(8)、Aesop(7)、Cliche(6)、Freddie(5)、Lisa(4)、Emma(3)、Lydia(2)、Amily(1)`，跳过前五名后选Lisa、Emma、Lydia、Amily。

## 3. 数据结构：一条pair保存一个角色

`pair<string,long long>` 的first保存姓名，second保存熟练度。角色名是多个字母，不能用只保存一个字符的char；阵营标记只有H/S一个字符，适合用char。熟练度最大为10^18，long long保证能容纳，常见32位int不够。

`vector<pair<string,long long>> sur;` 创建空容器；每次 `sur.push_back({name,exp})` 追加一个完整角色。若先写sur(n)，就已经有n条默认记录，再push_back会在它们之后继续追加。不能把当前角色通过内层循环赋给整个阵营，那样会把多条记录都覆盖成同一个角色。

姓名与熟练度始终保存在同一条pair中。sort移动的是整条记录，名字和熟练度不会分开。

`get<0>(hunt[2])` 与 `hunt[2].first` 都访问选中角色的姓名；`get<1>(hunt[2])` 与 `.second` 都访问熟练度。get不仅适用于tuple，也适用于pair；本题使用 `<utility>` 中的pair相关声明。

## 4. 比较器：a应该排在b前面吗？

默认sort对pair先比较first，相等再比较second。本题first是姓名，默认排序会优先按姓名字典序，后面再reverse也只是反转这种顺序，不会自动改成按熟练度排序。

这里单独提供比较规则：

```cpp
auto cmp = [](const auto& a, const auto& b) {
    return a.second > b.second;
};
```

当a的熟练度比b高时返回true，表示a应该在b前面，所以得到降序。比较器不是发出“立刻交换”的指令，具体比较和移动由sort安排；使用严格的 `>`，不要改成 `>=`。

- `[]`：本题规则只用参数a、b，不需要捕获外层变量。
- `a、b`：sort每次调用比较器时传入的两条完整角色记录，不固定对应某两个下标，main里不必有同名变量。
- `const auto&`：自动推导记录类型，通过引用读取，不复制整条pair，并禁止经该引用修改记录。当前原稿的 `auto&` 在本次编译测试中也通过；const是明确只读的改进，不把原写法误报为语法错误。

`reverse(v.begin(),v.end())` 是algorithm中的独立算法，不是vector的成员函数，不能写v.reverse(...)。本题已经直接降序排序，无需再反转。

## 5. 花括号决定执行顺序

正确过程是：**全部读入并分组 → 两个阵营各排序一次 → 输出所选角色**。

最早一版把排序和输出都放在while内，既会提前输出，又可能越界。第二版把输出移出while，但排序仍留在里面；最终仍能排好，不过每输入一条记录就重排两个容器，重复工作很大，可能超时。当前本地稿已经将两次sort移到while之后。

`while(sum--)` 每次先用减之前的值判断，再执行减1。在本题sum初始为n+m，循环体正好执行n+m次，写法本身没有问题。

初稿中的 `auto& [name,flag,exp]` 只在对应范围for的作用域内可用，不能结束循环后继续使用这些绑定名。声明里的 `&` 表示引用；表达式 `&flag` 才是取得地址。比较阵营应写 `flag == 'S'`，保存数据应使用name、exp的值，不要把它们的地址赋给字符或整数变量。

## 6. 当前原稿：完整保留

以下就是归档时从本机读取的当前代码，保留原来的格式与写法：

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>

using namespace std;

int main () {
    int n, m;
    cin >> n >> m;
    int sum = m + n;

    vector <pair<string, long long>> sur;
    vector <pair<string, long long>> hunt;
    while (sum --) {
        string name;
        char flag;
        long long exp;

        cin >> name >> flag >> exp;

        
        if(flag == 'S') {
            sur.push_back({name, exp});
        }

        else {
            hunt.push_back({name, exp});
        }
    }

    
    sort(sur.begin(), sur.end(), [](auto &a, auto &b){
            return a.second > b.second;
        });
        sort(hunt.begin(), hunt.end(), [](auto &a, auto &b){
            return a.second > b.second;
        });


        
        cout << get<0>(hunt[2]) << endl;
        
        for(int i = 5; i < 9; i++) {
            cout << get<0>(sur[i]) << endl;
        }
}
```

## 7. 完整整理版

保留vector、pair、while(sum--)和get<0>的方案，仅统一格式并让两个阵营共用同一个只读比较器：

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int sum = n + m;

    vector<pair<string, long long>> sur;
    vector<pair<string, long long>> hunt;

    while (sum--) {
        string name;
        char flag;
        long long exp;
        cin >> name >> flag >> exp;

        // 每条记录只追加到所属阵营。
        if (flag == 'S') {
            sur.push_back({name, exp});
        } else {
            hunt.push_back({name, exp});
        }
    }

    // 全部读入后，各按熟练度降序排序一次。
    auto cmp = [](const auto& a, const auto& b) {
        return a.second > b.second;
    };
    sort(sur.begin(), sur.end(), cmp);
    sort(hunt.begin(), hunt.end(), cmp);

    cout << get<0>(hunt[2]) << '\n'; // 跳过被禁用的前两名。
    for (int i = 5; i < 9; ++i) { // 跳过前五名，再选四名。
        cout << get<0>(sur[i]) << '\n';
    }

    return 0;
}
```

输入输出加速放在第一次cin/cout之前；本程序只用C++流，不与scanf/printf混用。`'\n'` 只换行，endl还会刷新缓冲区；本题原稿只输出5行，endl不是主要性能问题。

## 8. “缺少初始化表达式”的截图如何记录

> [!warning] 原因尚未定位
> 用户提供的截图只有“缺少初始化表达式”这条诊断，没有红色波浪线所在行或上下文，不能据此确定是lambda、初始化语法、前面的括号还是编辑器配置问题。当前读取的源码实际C++17编译通过，这并不能反推出当时截图的具体原因；暂不把它写成已解决的错误。

以后定位时保留报错所在行及前后几行；若在sort附近，保留完整的sort调用。先区分编辑器提示与真实编译器错误，再根据位置检查语法。

## 9. 复杂度与验证

分别排序的时间复杂度为O(n log n + m log m)，读入O(n+m)，输出固定5行；存储两组角色需要O(n+m)空间（名字长度最多10）。输入循环内重复排序会显著增加工作量，应放到读入结束之后。

当前原稿与整理版均通过严格C++17编译（Wall、Wextra、pedantic及标准库下标断言），每版26组，共52次运行与独立参考一致。参考实现显式取得禁用集合，再从剩余角色中选人；覆盖题目样例、最小人数、10^18熟练度、更多候选时仍只输出5行、反向/混合输入、20组随机及n=m=100000。

原稿归档与源文件SHA-256相同，源文件未改。验证明细：[verification.json](D:/Obsidian/tmp/b3680-archive/verification.json)。未线上提交；未实测原生Obsidian或手机渲染。

## 10. 留下三条结论

1. 分组时追加整条记录；按熟练度比较second，姓名和数值一起移动。
2. 先读完再排序，最后输出；花括号的位置决定执行次数。
3. 降序后选hunt[2]、sur[5]～sur[8]，固定输出5行。下一次独立复写并解释这些下标，再判断是否掌握。
