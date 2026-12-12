---
tags: [学科笔记, Cpp, 练习, vector, 候选筛选]
cssclasses: [cpp-learning-note]
日期: 2026-08-17
题目: B3723 Coin Selection G
状态: 已完成，候选筛选模型需继续巩固
---

# B3723 Coin Selection G

> [!note]
> Farmer John 与 Bessie 轮流拿硬币。每回合优先拿“不超过自己钱包总额的最大硬币”；若所有硬币都超过钱包总额，则拿桌面上最小的硬币。

## 🗺️ 今日知识地图

| 知识点 | 核心理解 | 状态 |
|---|---|---|
| 统一回合模型 | 两人的动作相同，只让 `currentSum` 随回合变化 | 🟢 已理解 |
| 候选下标 | `chosen=-1` 表示尚未找到，找到后保存硬币下标 | 🟡 需巩固 |
| 遍历维护最优答案 | 每个新元素都与“目前最优候选”比较 | 🟡 需巩固 |
| 局部与整体判断 | 一枚硬币不符合，不等于整张桌子都不符合 | 🟢 已理解 |
| 下标与面额 | `chosen` 用于定位，`table[chosen]` 才用于求和 | 🟡 新踩坑 |

---

## 一、速查表

| 要做什么 | 写法 | 含义 |
|---|---|---|
| 判断当前玩家 | `turn % 2` | 偶数是 Farmer，奇数是 Bessie |
| 读取当前钱包 | `currentSum = ... ? farmerSum : bessieSum` | 每回合只复制当前玩家的总额 |
| 表示尚未找到候选 | `int chosen = -1` | `-1` 不是合法下标 |
| 保留最大可行硬币 | `table[i] > table[chosen]` | 当前硬币更优才更新下标 |
| 找最小硬币 | `table[i] < table[chosen]` | 与目前记录的最小硬币比较 |
| 删除选中硬币 | `erase(begin()+chosen)` | 下标转换成迭代器位置 |

## 二、题目整体思路

这道题不需要分别写一套 Farmer 代码和一套 Bessie 代码。两人的选择规则完全相同，只有“当前钱包总额”和“最后把硬币加给谁”不同，因此可以用 `turn` 表示当前回合，用 `currentSum` 临时保存当前玩家的钱包总额。

```text
桌面还有硬币
      ↓
根据 turn 取得当前玩家的钱包总额
      ↓
扫描：寻找不超过 currentSum 的最大硬币
      ↓
chosen 仍为 -1？──是──→ 再扫描：寻找最小硬币
      │
      否
      ↓
把 table[chosen] 加给当前玩家
      ↓
erase 删除，进入下一回合
```

> [!tip] 组织代码的核心
> 先写“一名当前玩家的一回合”，再让循环不断换人；共同动作只写一次，差异交给 `turn` 和变量处理。

## 三、三个决定结果的修改点

### 1. 输入与基础状态

- 输入只需要遍历 `table` 一次，不能嵌套读取成 $n^2$ 次。
- 面额达到 $10^{16}$，硬币和钱包总额必须使用 `long long`。
- `long long Fsum, Bsum = 0;` 只初始化了 `Bsum`；应分别写成 `farmerSum = 0`、`bessieSum = 0`。

### 2. 下标与面额不能混用

`chosen`、`minIndex` 保存的是 vector 下标。它们用于访问和删除：

```cpp
table[chosen]                       // 选中硬币的面额
table.erase(table.begin() + chosen); // 删除选中位置
```

如果把 `chosen` 本身加入钱包，加入的只是位置编号，不是硬币面额。

### 3. 判断整张桌子必须等扫描结束

循环内部的 `if` 只判断当前的 `table[i]`。某一次条件失败，只能说明这一枚硬币不合适，不能立刻进入“拿最小硬币”的分支。

只有完整扫描结束后：

```cpp
if (chosen == -1)
```

仍然成立，才能确认桌面上没有任何符合条件的硬币。

## 四、一次候选更新演示

假设当前钱包总额为 `6`，桌面为：

```text
下标：     0   1   2
面额：     5   8   4
currentSum = 6
```

```text
i=0：5 <= 6，第一次找到候选，chosen=0
i=1：8 > 6，这一枚不能拿，chosen 仍为 0
i=2：4 <= 6，但 4 不大于当前候选 5，不更新
```

最终：

```cpp
chosen == 0;
table[chosen] == 5;
```

这里 `i=1` 条件失败时不能立刻拿最小硬币，因为前面已经找到合法的面额 `5`。

## 五、整理后的完整代码

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> table(n);
    for (auto& coin : table) {
        cin >> coin;
    }

    long long farmerSum = 0;
    long long bessieSum = 0;

    // 每次循环只完成一个玩家的一回合
    for (int turn = 0; !table.empty(); turn++) {
        long long currentSum =
            (turn % 2 == 0) ? farmerSum : bessieSum;

        int chosen = -1;  // -1 表示尚未找到符合条件的硬币

        // 在面额不超过钱包总额的硬币中，保留面额最大的下标
        for (int i = 0; i < static_cast<int>(table.size()); i++) {
            if (table[i] <= currentSum &&
                (chosen == -1 || table[i] > table[chosen])) {
                chosen = i;
            }
        }

        // 扫描完整张桌子仍未找到候选，才改为寻找最小硬币
        if (chosen == -1) {
            chosen = 0;

            for (int i = 1; i < static_cast<int>(table.size()); i++) {
                if (table[i] < table[chosen]) {
                    chosen = i;
                }
            }
        }

        if (turn % 2 == 0) {
            farmerSum += table[chosen];
        } else {
            bessieSum += table[chosen];
        }

        table.erase(table.begin() + chosen);
    }

    cout << farmerSum << ' ' << bessieSum << '\n';
    return 0;
}
```

### 复杂度

每回合最多扫描桌面两次，并从 vector 中删除一个元素：

$$
\text{时间复杂度}=O(n^2)
$$

桌面 vector 最多保存 $n$ 枚硬币：

$$
\text{额外空间复杂度}=O(n)
$$

## 六、原始手写代码与问题

> [!abstract]- 🧾 原始手写版本 `B3723_err.cpp`
> ```cpp
> #include <iostream>
> #include <vector>
> using namespace std;
> int main() {
>     long long n;
>     cin >> n;
>     vector <long long> table(n);
>     
>     vector <long long> v2;
>
>     for(auto & x :table) cin >> x;
>
>     //第一轮
>     //Farmer (1)
>     long long min1 = 0;
>     for(int k=0;k<n;k++) {
>         if(table[k+1] > table[k]) {min1 = k;}
>     }
>     table.erase(table.begin() + min1);
>     vector <long long> v1{min1};
>     //Bessie (1)
>     long long min2 = 0;
>     for(int k=0;k<n;k++) {
>         if(table[k+1] > table[k]) {min2 = k;}
>     }
>     table.erase(table.begin() + min2);
>     vector <long long> v2{min2};
>     //一次以后的
>     for(int i = 0;i<2;i++) {
>         for(int j=i;j<n-1;j+2) {
>             if(j%2==0) { //Faramer's time
>                 for (int k=0;k<table.size();k++) {
>                     long long tablesum = 0;
>                     for (int m=0;m<table.size();m++) {
>                         tablesum += table[m];
>                     }
>
>                     long long v1sum = 0;
>                     for (int m=0;m<v1.size();m++) {
>                         v1sum += v1[m];
>                     }
>
>                     long long tablemin = 0;
>                     for(int w=0;w<table.size();w++) {
>                         if(table[w+1] > table[w]) {tablemin = w;}
>                     }
>
>                     long long tablemax0 = 0;
>                     for(int w=0;w<table.size();w++) {
>                         if(table[w]<=v1sum) {tablemax0 = w;}
>                     }
>
>                     if(tablemin > v1sum) {
>                         v1.push_back(tablemin);
>                         table.erase(table.begin() + tablemin);
>                     }
>                     else {
>                         v1.push_back(tablemax0);
>                         table.erase(table.begin() + tablemax0);
>                     }
>                 }
>             }
>             else { //Bessie's time
>                 for (int k=0;k<table.size();k++) {
>                     long long tablesum = 0;
>                     for (int m=0;m<table.size();m++) {
>                         tablesum += table[m];
>                     }
>
>                     long long v2sum = 0;
>                     for (int m=0;m<v1.size();m++) {
>                         v2sum += v1[m];
>                     }
>
>                     long long tablemin = 0;
>                     for(int w=0;w<table.size();w++) {
>                         if(table[w+1] > table[w]) {tablemin = w;}
>                     }
>
>                     long long tablemax0 = 0;
>                     for(int w=0;w<table.size();w++) {
>                         if(table[w]<=v2sum) {tablemax0 = w;}
>                     }
>
>                     if(tablemin > v2sum) {
>                         v2.push_back(tablemin);
>                         table.erase(table.begin() + tablemin);
>                     }
>                     else {
>                         v2.push_back(tablemax0);
>                         table.erase(table.begin() + tablemax0);
>                     }
>                 }
>             }
>         }
>     }
>     long long sum1, sum2;
>     for(int i = 0;i<v1.size();i++) {
>         sum1 += v1[i];
>     }
>     for(int i = 0;i<v2.size();i++) {
>         sum2 += v2[i];
>     }
>
>     cout << sum1 << ' ' << sum2 << endl;
> }
> ```

### 原始版本的主要问题

| 原写法 | 问题 | 修改方向 |
|---|---|---|
| `table[k+1]`，且 `k<n` | 最后一轮访问越界 | 用候选下标和当前元素比较 |
| `v1.push_back(min1)` | 把下标当成面额 | 加入 `table[min1]` |
| `j+2` | 没有修改 `j` | 本题改为统一的单回合循环 |
| Farmer / Bessie 各写一套 | 逻辑大量重复且容易写错对象 | 用 `turn` 和 `currentSum` 共用选择逻辑 |
| Bessie 求和时遍历 `v1` | 使用了错误的钱包 | 直接维护两个独立总额 |
| `sum1、sum2` 未初始化 | 第一次使用就读取垃圾值 | 初始化为 `0` |

## 七、今日踩坑与复习清单

| 踩坑 | 原因 | 以后怎么检查 |
|---|---|---|
| 相邻元素不断比较却没得到全局最小值 | 没把“目前最小候选”传到下一轮 | 每次与 `table[minIndex]` 比较 |
| 把 `minIndex=0` 理解成最小面额为 0 | 混淆候选下标和硬币面额 | 变量名带上 `Index` |
| 想在循环内的 `if` 后直接 `else` 找最小值 | 把单个元素失败误认为全部失败 | 扫描结束后检查 `chosen==-1` |
| `long long Fsum, Bsum=0` | 只初始化了最后一个变量 | 分别写 `Fsum=0, Bsum=0` |
| 重复写两套玩家逻辑 | 没先抽象“当前玩家” | 先写一回合，再让 `turn` 换人 |

> [!success] 本题只记住三件事
> 1. `chosen` 保存下标，`table[chosen]` 才是面额。
> 2. 遍历时始终把新元素与“目前最优候选”比较。
> 3. “所有元素都不符合”只能在整轮扫描结束后判断。

## 🔗 关联

- [[C++字典（呕心沥血版）#4. 循环与基础算法思路]]
- [[C++字典（呕心沥血版）#7. `vector` 与常用 STL]]
- [[README]]
- [[深坑！]]
