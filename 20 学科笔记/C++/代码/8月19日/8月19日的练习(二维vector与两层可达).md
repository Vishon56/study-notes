---
tags: [学科笔记, Cpp, 练习, vector, 二维vector, 图, 可达性]
cssclasses: [cpp-learning-note]
日期: 2026-08-19
题目: B3765 超链接
状态: 已完成，二维 vector 与两层可达关系已理解
---
＇
# 8月19日的练习(二维vector与两层可达)

> [!note]
> 从 1 号网页出发，统计点击 **不超过两次**超链接能够到达的不同网页。点击 0 次时，1 号网页本身也算能够到达。

## 🗺️ 今日知识地图

| 知识点 | 核心理解 | 状态 |
|---|---|---|
| 不规则二维 `vector` | 每一行长度可以不同，适合保存每个网页的超链接 | 🟢 已理解 |
| 网页编号与下标 | 网页 `id` 对应 `urls[id-1]` | 🟢 已理解 |
| 范围 `for` 的对象 | `url` 是一整行，`id` 是这一行中的网页编号 | 🟢 已理解 |
| 两层可达 | 外层代表第一次点击，内层代表第二次点击 | 🟢 已理解 |
| 去重统计 | `visited[id]=true` 让同一网页只计数一次 | 🟢 已理解 |

---

## 一、这次整理的修改点

1. 保留你原来的两层遍历思路，只把 `auto&` 改为更直观的 `int` 或 `vector<int>&`，让变量身份一眼可见。
2. 将 `visited` 整理为 `vector<bool>(n+1, false)`，明确它保存的是“是否到达”，并继续使用网页编号直接作下标。
3. 补上中文注释、`return 0` 和 `cout << '\n'`；不增加第三层循环，因为题目最多点击两次。

## 二、整体思路

先把每个网页能直接跳转到哪里保存到 `urls`。其中：

$$
\text{网页编号 }id \quad\longleftrightarrow\quad \text{存储行 }urls[id-1]
$$

然后用 `visited` 记录网页是否出现过：

- `visited[1]=true`：点击 0 次时就在 1 号网页；
- 遍历 `urls[0]`：完成第一次点击；
- 对每个第一次到达的 `id`，遍历 `urls[id-1]`：完成第二次点击；
- 最后统计 `visited` 中有多少个 `true`。

> [!warning]
> 内层得到 `id2` 后只执行 `visited[id2]=true`，并没有继续遍历 `urls[id2-1]`，所以程序不会自动进行第三次点击。

## 三、整体流程图

```mermaid
flowchart TD
    A["读入 N，创建 N 行 urls"] --> B["逐行读入 m 和 m 个目标网页"]
    B --> C["visited[1] = true：点击 0 次"]
    C --> D["遍历 urls[0]，取出一个 id"]
    D --> E["visited[id] = true：点击 1 次"]
    E --> F["遍历 urls[id-1]，取出一个 id2"]
    F --> G["visited[id2] = true：点击 2 次"]
    G --> H{"当前 id 的链接遍历完了吗？"}
    H -- "没有" --> F
    H -- "完成" --> I{"urls[0] 还有下一个 id 吗？"}
    I -- "有" --> D
    I -- "没有" --> J["统计 visited 中 true 的数量"]
    J --> K["输出能够到达的不同网页数"]
```

## 四、输入与二维 vector 的对应关系

样例输入的网页部分：

```text
2 2 3
3 3 4 1
2 4 5
1 6
1 6
1 5
```

每行开头的数字是 `m`，只说明这一行后面有几个网页编号，**不会存入 `urls`**：

| 输入行 | 网页 | `m` | 真正存入的内容 |
|---|---:|---:|---|
| `2 2 3` | 1 号 | 2 | `urls[0] = {2, 3}` |
| `3 3 4 1` | 2 号 | 3 | `urls[1] = {3, 4, 1}` |
| `2 4 5` | 3 号 | 2 | `urls[2] = {4, 5}` |
| `1 6` | 4 号 | 1 | `urls[3] = {6}` |
| `1 6` | 5 号 | 1 | `urls[4] = {6}` |
| `1 5` | 6 号 | 1 | `urls[5] = {5}` |

可以把它想成：

```text
urls
├─ urls[0] 代表网页 1：2, 3
├─ urls[1] 代表网页 2：3, 4, 1
├─ urls[2] 代表网页 3：4, 5
├─ urls[3] 代表网页 4：6
├─ urls[4] 代表网页 5：6
└─ urls[5] 代表网页 6：5
```

## 五、我有疑问的代码：逐行批注

> [!tip]
> 这一节只逐行解释你在学习过程中明确问过的部分；完整程序仍在后面统一保留一次。

### 1. 读取不规则二维 vector

```cpp
vector<vector<int>> urls(n);
```

创建 `n` 行。第 `0` 行代表 1 号网页，第 `1` 行代表 2 号网页，以此类推；此时每一行都是空的。

```cpp
for (auto& url : urls) {
```

`url` 每轮引用一整行，而不是一个网页编号。循环会依次处理 `urls[0]、urls[1]……urls[n-1]`。

```cpp
    int m;
    cin >> m;
```

读入当前网页的超链接数量。`m` 是说明数字，不属于链接内容，所以不放入 `url`。

```cpp
    url.resize(m);
```

把当前这一行扩展为 `m` 个位置，下一行范围 `for` 才有 `m` 个已有元素可供写入。

```cpp
    for (auto& x : url) cin >> x;
```

依次给当前行的 `m` 个位置输入目标网页编号。`x` 使用引用，因此输入会真正写进 `url`。

关于你写在这里的问题：不用 `resize` 也可以，但要把输入改为 `push_back`：

```cpp
for (int j = 0; j < m; j++) {
    int x;
    cin >> x;
    url.push_back(x);
}
```

`push_back` 会按照输入顺序追加，**不需要 `reverse`**。例如依次输入 `2 3`，保存结果就是 `{2,3}`。

### 2. 为什么是 `urls[0]`

```cpp
for (auto& id : urls[0]) {
```

`urls[0]` 只表示第一行，也就是 1 号网页上的所有链接。它不会从第一行继续向下遍历所有行。样例中 `id` 会先等于 `2`，再等于 `3`。

```cpp
    visited[id] = true;
```

把第一次点击到达的网页标记为可达。这里的 `id` 是网页编号，不是 `urls` 的下标。

### 3. `id-1` 为什么不是每次自动加一

```cpp
    for (auto& id2 : urls[id - 1]) {
```

`id` 是外层刚刚取出的网页编号。由于网页从 1 编号、`vector` 从下标 0 开始，所以用 `id-1` 找到对应行：

```text
id = 2  →  urls[1]  →  2 号网页的链接
id = 3  →  urls[2]  →  3 号网页的链接
```

`id-1` 本身不会递增。外层循环只是把 `id` 依次重新赋成 `urls[0]` 中的元素；这些编号碰巧是 `2、3` 时，得到的下标才碰巧是 `1、2`。如果第一行是 `{5,2,6}`，对应下标会是 `{4,1,5}`，并不连续。

```cpp
        visited[id2] = true;
```

把第二次点击到达的网页标记为可达。这里只是标记，没有写 `urls[id2-1]` 的新循环，因此不会继续打开 `id2` 网页中的链接。

### 4. `N` 的真正作用

```cpp
int n;
cin >> n;
vector<vector<int>> urls(n);
```

最上面的 `N` 表示局域网一共有多少个网页。它决定：

- 创建多少行 `urls`；
- 后面必须读入多少行网页信息；
- 合法网页编号的范围是 `1～N`；
- `visited` 需要开到 `n+1`。

如果把样例中的 `6` 改成更大的数，同时补齐新增网页的输入行，而新增网页在两次点击内不可达，最后答案可能仍是 `5`。但 `N` 并非“没有影响”，因为它控制了整个输入和存储规模。

## 六、一次数据演示

使用样例中的二维 `vector`：

```text
urls[0] = {2, 3}
urls[1] = {3, 4, 1}
urls[2] = {4, 5}
```

执行过程：

```text
点击 0 次：标记网页 1

第一次点击到网页 2：
  标记 2
  再遍历 urls[2-1] = urls[1]，标记 3、4、1

第一次点击到网页 3：
  标记 3
  再遍历 urls[3-1] = urls[2]，标记 4、5
```

最终被标记的是 `{1,2,3,4,5}`，所以答案为 `5`。网页 6 要从网页 4 或 5 再点击一次才能到达，那已经是第三次点击，因此不能计入。

## 七、整理后的完整代码

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    // urls[i] 保存第 i+1 号网页能够直接跳转到的网页编号
    vector<vector<int>> urls(n);

    for (vector<int>& url : urls) {
        int m;
        cin >> m;

        url.resize(m);
        for (int& target : url) {
            cin >> target;
        }
    }

    // 网页编号从 1 开始，因此开 n+1 个位置，直接用编号作下标
    vector<bool> visited(n + 1, false);
    visited[1] = true;  // 点击 0 次时位于 1 号网页

    // 第一次点击：只遍历 1 号网页上的链接
    for (int id : urls[0]) {
        visited[id] = true;

        // 第二次点击：遍历第一次到达的 id 号网页上的链接
        for (int id2 : urls[id - 1]) {
            visited[id2] = true;
        }
    }

    int count = 0;
    for (bool isVisited : visited) {
        count += isVisited;
    }

    cout << count << '\n';
    return 0;
}
```

### 复杂度

设所有网页的超链接总数为 $E$。读入全部数据、保存链接和最终统计合计最多需要：

$$
\text{时间复杂度}=O(N+E)
$$

二维 `vector`、访问标记需要：

$$
\text{空间复杂度}=O(N+E)
$$

## 八、我的原始代码

> [!abstract]- 🧾 展开 `B3765.cpp` 手写版本
> ```cpp
> #include <iostream>
> #include <vector>
> using namespace std;
> int main() {
>     int n;
>     cin >> n;
>     vector <vector<int>> urls(n);
>     for(auto&url:urls) {
>         int m;
>         cin >> m;
>         url.resize(m);
>         for(auto &x:url) cin >> x; //提问：如果这里不用resize直接push_back，最后reverse可否
>     }
>     vector <int> visited (n+1);
>     visited[1] = true;
>     for(auto &id : urls[0]) { //遍历第一行
>         visited[id] = true; //将第一行对应的网站遍历
>         for (auto &id2:urls[id -1 ]) { //跳转上一行提到的网站
>             visited[id2] = true;
>         }
>     }
>     int count = 0;
>     for(auto &vis:visited) count += vis;
>     cout << count << endl;
> }
> ```

## 九、今日踩坑

| 疑问 / 易错理解 | 正确模型 |
|---|---|
| 以为每行第一个 `m` 也进入 `urls` | `m` 只控制随后读几个网页编号 |
| 以为 `urls[0]` 会从第一行遍历到最后一行 | 它只是一整行：1 号网页的链接 |
| 以为 `id-1` 每轮自动递增 | `id` 来自这一行的实际元素，减 1 只是编号转下标 |
| 以为内层会继续运行 `id2` 网页的链接 | 只有显式遍历 `urls[id2-1]` 才会发生第三次点击 |
| 以为不用 `resize` 就要 `reverse` | `push_back` 按输入顺序追加，不需要逆序 |

> [!success] 本题只记住三件事
> 1. `urls[i]` 保存的是第 `i+1` 号网页的直接链接，网页 `id` 对应 `urls[id-1]`。
> 2. 外层遍历 `urls[0]` 是第一次点击，内层遍历 `urls[id-1]` 是第二次点击。
> 3. `visited` 负责去重；只标记 `id2` 不会自动继续第三次跳转。

## 🔗 关联

- [[C++字典（呕心沥血版）#7. `vector` 与常用 STL]]
- [[README]]
- [[深坑！]]
