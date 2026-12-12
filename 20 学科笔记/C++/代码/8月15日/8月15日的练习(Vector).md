---
tags: [学科笔记, Cpp, 练习]
cssclasses: [cpp-learning-note]
日期: 2026-08-15
类型: 练习
---

# 8月15日的练习(Vector)

> 课程：跟 B 站课程学 C++（Vector 专题 + 刷题课）  
> 今日主题：**Vector 基础 / 迭代器 / 增删操作 / 旋转排列 / 进制转换**

## 🗺️ 今日知识地图

- [[#一、概念学习｜Vector]]
  - [[#1. 创建、初始化与访问]]
  - [[#2. 输入、输出与比较]]
  - [[#3. 常用成员函数]]
  - [[#4. 迭代器与位置规则]]
  - [[#5. erase、insert 与 pop_back]]
- [[#二、刷题记录]]
  - [[#B3688 旋转排列]]
  - [[#B3849 进制转换]]
- [[#三、我的课程原始代码]]
- [[#四、整理后的 Vector 完整代码]]
- [[#五、今日踩坑与速查]]

---

## 一、概念学习｜Vector

### Vector 速查表

| 类别 | 写法 | 说明 |
|---|---|---|
| 访问 | `v[i]` / `v.at(i)` | `at()` 检查越界 |
| 尾部追加 | `v.push_back(x)` | `size()+1` |
| 尾部删除 | `v.pop_back()` | `size()-1` |
| 首尾元素 | `v.front()` / `v.back()` | 空容器不能调用 |
| 判空 | `v.empty()` | 空返回 true |
| 迭代器 | `v.begin()` / `v.end()` | end 是尾后位置 |
| 删除 | `v.erase(pos)` | pos 必须指向元素 |
| 插入 | `v.insert(pos,x)` | 在 pos 之前插入 |
| 反转 | `reverse(first,last)` | 左闭右开区间 |

### 1. 创建、初始化与访问

Vector 是 STL 提供的**动态数组**，使用前需要：

```cpp
#include <vector>
```

| 写法 | 含义 |
|---|---|
| `vector<int> v;` | 空 Vector，`size()==0` |
| `vector<int> v(5);` | 5 个整数，默认都是 0 |
| `vector<int> v(5,1);` | 5 个整数，全部为 1 |
| `vector<int> v{1,2,3};` | 元素依次为 1、2、3 |
| `vector<int> v2(v1);` | 拷贝 v1 的全部元素 |
| `vector<vector<int>> v(2,vector<int>(8,3));` | 2 行 8 列，全部为 3 |

- `v[i]`：直接访问，不检查越界；
- `v.at(i)`：访问前检查下标，越界会抛出异常；
- 空 Vector 没有第 0 个元素，不能直接使用 `v[0]`。

> [!tip] 通俗地说
> `vector<int> v;` 只是准备了一个空盒子；`push_back()` 才是往盒子里真正放东西。

### 2. 输入、输出与比较

元素个数未知时，可以逐个追加：

```cpp
vector<int> v;
for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    v.push_back(x);
}
```

元素个数已知时，可以先确定大小：

```cpp
vector<int> v(n);
for (auto& x : v) {
    cin >> x;
}
```

Vector 支持整体赋值和字典序比较：

```cpp
v1 = v2;
cout << (v1 < v3);
```

字典序会从第一个元素开始逐位比较；前面完全相同时，更短的 Vector 更小，空 Vector 比非空 Vector 小。

### 3. 常用成员函数

| 写法 | 作用 |
|---|---|
| `v.front()` / `v.back()` | 第一个 / 最后一个元素 |
| `v.size()` | 当前元素数量 |
| `v.empty()` | 判断是否为空 |
| `v.clear()` | 删除全部元素 |
| `v.push_back(x)` | 在末尾新增 x |
| `v.pop_back()` | 删除末尾元素 |
| `v.resize(n,x)` | 调整大小，新增位置用 x 填充 |

`size()` 表示元素数量，删除元素后会减少；`capacity()` 表示已申请的容量，通常不会因为一次删除而同步减小。

### 4. 迭代器与位置规则

```text
下标：       0            1            2            3           4
位置：    begin()     begin()+1     begin()+2     end()-1      end()
            ↓            ↓            ↓            ↓           ↓
元素：     [10]         [20]         [30]         [40]       [无元素]
```

- `begin()` 指向第一个实际元素；
- `begin()` 到 `end()-1` 都可以指向实际元素；
- `end()-1` 指向最后一个元素；
- `end()` 是尾后位置，没有值，不能解引用；
- 长度为 `n` 时，有效下标是 `0～n-1`，下标 `n` 对应尾后位置。

```cpp
*v.begin();        // 第一个元素
*(v.begin() + 1);  // 第二个元素
*(v.end() - 1);    // 最后一个元素
// *v.end();       // 错误：end() 不指向元素
```

### 5. `erase`、`insert` 与 `pop_back`

| 操作 | 位置要求 | 说明 |
|---|---|---|
| `v.pop_back()` | 只能是末尾 | 删除最后一个元素 |
| `v.erase(pos)` | pos 必须指向实际元素 | 删除一个元素 |
| `v.erase(first,last)` | `[first,last)` | 删除左闭右开区间 |
| `v.insert(pos,x)` | pos 是插入点 | 在 pos 之前插入 x |

```cpp
v.erase(v.end() - 1); // 正确：最后一个实际元素
// v.erase(v.end());  // 错误：end() 处没有元素

v.insert(v.begin(), 5); // 插入开头
v.insert(v.end(), 50);  // 插入末尾，合法
```

> [!success] 一句话掌握
> `erase` 必须找到真实元素才能删；`insert` 找的是元素之间的插入点，因此可以使用 `end()`。

---

## 二、刷题记录

### B3688 旋转排列

#### 题目核心

每轮必须严格执行：**右移一次 → 输出 → 判断最后一个元素是否为 n**。因为第一次判断前必须先执行一次，所以使用 `do while`。

```text
[1,4,2,3] → [3,1,4,2] → [2,3,1,4]
                              最后一位为 n，结束
```

> [!example]- 我的原始代码（保留提问与学习过程）
> ```cpp
> #include <iostream>
> #include <vector> *// vector头文件*
> using namespace std;
>
> int main() {
>     int n;
>     cin >> n;
>     vector<int>p(n);
>
>     for(auto&x:p) {
>         cin >> x;
>     }
>     
>     do {int a=p.back();
>         p.erase(p.begin()+n-1);
>         p.insert(p.begin(), a);
>         for(auto&x:p) {
>             cout << x << ' ';
>         }cout << endl;
>
>     }while(p.back()!=n);
> }
> ```
>
> 原始问题：`erase` 和 `pop_back` 有什么区别？`begin()`、`end()-1`、`end()` 分别指向哪里？`insert(end())` 与 `erase(end())` 的位置规则是否相同？

#### 关键修改

- 删除位置永远是末尾，`pop_back()` 比 `erase(end()-1)` 更直接；
- 先使用 `back()` 保存末尾值，再删除并插入开头；
- `do while` 与题目“先操作、后判断”的顺序完全一致。

#### 最终代码

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> p(n);
    for (auto& x : p) {
        cin >> x;
    }

    do {
        int a = p.back();       // 保存末尾
        p.pop_back();           // 删除末尾
        p.insert(p.begin(), a); // 插入开头

        for (auto& x : p) {
            cout << x << ' ';
        }
        cout << endl;
    } while (p.back() != n);

    return 0;
}
```

> [!success] 一句话总结
> 保存末尾 → 删除末尾 → 插入开头 → 输出 → 判断，正好组成一次旋转循环。

### B3849 进制转换

#### 题目核心与通式

设十进制数为 `N`，目标进制为 `R`：

```text
当前位：dᵢ = Nᵢ % R
下一轮：Nᵢ₊₁ = ⌊Nᵢ / R⌋
```

余数按照低位到高位产生，最终要倒序排列：

```text
(dₖ dₖ₋₁ … d₁ d₀)ᴿ
```

验算公式：

```text
N = d₀×R⁰ + d₁×R¹ + … + dₖ×Rᵏ
```

例如：

```text
121 ÷ 3 = 40 …… 1
 40 ÷ 3 = 13 …… 1
 13 ÷ 3 =  4 …… 1
  4 ÷ 3 =  1 …… 1
  1 ÷ 3 =  0 …… 1

(121)₁₀ = (11111)₃
```

> [!example]- 我的原始代码与优化过程
> **第一次作答：保存余数后正序输出**
>
> ```cpp
> #include <iostream>
> #include <vector>
> using namespace std;
>
> int main() {
>     int N,R;
>     cin >> N >> R;
>     vector<int> a;
>
>     while(N) {
>        a.push_back(N%R);
>        N = N/R;
>     }
>     for(int i=0;i<a.size();i++) {
>         cout << a[i] << ' ';
>     }
>     cout << endl;
> }
> ```
>
> **第二次作答：手动倒序，字符转换位置不正确**
>
> ```cpp
> #include <iostream>
> #include <vector>
> using namespace std;
>
> int main() {
>     int N,R;
>     cin >> N >> R;
>     vector<int> a;
>
>     while(N) {
>        a.push_back(N%R);
>        N = N/R;
>     }
>     for(int i=(int)(a.size()-1);0<=i;i--) {
>         if(a[i] < 10) cout << a[i] << endl;
>         else cout << 'A' + (char)(a[i] - 10) << endl;
>     }
> }
> ```
>
> **第三次作答：改用 `reverse()`，但仍用已经归零的 N 控制输出**
>
> ```cpp
> #include <iostream>
> #include <vector>
> #include <algorithm>
> using namespace std;
>
> int main() {
>     int N,R;
>     cin >> N >> R;
>     vector<int> a;
>
>     while(N) {
>        a.push_back(N%R);
>        N = N/R;
>     }
>     reverse(a.begin(), a.end());
>     for (int i=0;i<N;i++) {
>         if(a[i] < 10) cout << a[i];
>         else cout << char('A' +(a[i] - 10));
>     }
>     cout << endl;
> }
> ```
>
> 学习中的提问：为什么余数要倒序？`char('A'+x-10)` 如何得到字母？`size()` 本身非负，为什么还会讨论无符号下溢？`reverse()` 的范围是什么？

#### 关键修改

- 余数是从低位开始产生的，需要倒序；
- `10～35` 使用 `char('A'+x-10)` 映射成 `A～Z`；
- 取余循环结束后 `N==0`，输出边界必须使用 `a.size()`；
- 整个进制数应连续输出，不能每一位都使用 `endl`。

#### 字符转换

`char` 属于整数类型，字符参加运算时会转换为字符编码。应先完成整个编码计算，再把最终结果转成字符：

```cpp
char('A' + a[i] - 10)
```

例如余数为 15：

```text
'A' + 15 - 10 = 'A' + 5 = 'F'
```

错误写法只转换了中间的偏移量，加法后又会变成整数：

```cpp
'A' + (char)(a[i] - 10)
```

#### 两种倒序方案

| 方案 | Vector 是否改变 | 输出方式 |
|---|---|---|
| `reverse(a.begin(),a.end())` | 真正翻转元素 | 从前向后 |
| `for (i=size-1;i>=0;i--)` | 保持原顺序 | 从后向前 |

手动倒序版本：

```cpp
for (int i = (int)a.size() - 1; i >= 0; i--) {
    if (a[i] < 10) cout << a[i];
    else cout << char('A' + a[i] - 10);
}
cout << endl;
```

`reverse()` 复习：

```cpp
#include <algorithm>
reverse(a.begin(), a.end()); // 左闭右开 [begin,end)
```

#### 最终代码

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;

    vector<int> a;
    while (N) {
        a.push_back(N % R);
        N /= R;
    }

    reverse(a.begin(), a.end());

    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] < 10) cout << a[i];
        else cout << char('A' + a[i] - 10);
    }

    cout << endl;
    return 0;
}
```

> [!success] 一句话总结
> 十进制转 R 进制：除 R 取余、余数倒序、10～35 映射为 A～Z。

---

## 三、我的课程原始代码

> [!example]- 查看完整原始代码（保留提问）
> 以下内容保留最初的写法和注释提问；`*//` 是复制材料产生的格式残留。
>
> ```cpp
> #include <iostream>
> #include <vector> *// vector头文件*
> using namespace std;
> int main() {
>     vector<int> vi;
>     vector<double> vd;
>     vector<vector<int>> vvi;
>
>     *//索引*
>     vi[0];
>     vi[5];
>     vi.at(0);
>     vi.at(5); *//at会检测下标是否越界，越界就会报错*
>
>     *//vector输入*
>     int n;
>     cin >> n;
>     for (int i=0;i<n;i++) {
>         int x;
>         cin >> x;
>         vi.push_back(x);*//1.不理解为什么要这么用*
>     }
>     *//vector输出(1)*
>     for (int i = 0;i<vi.size();i++) {
>         cout << vi[i] << endl;
>     }
>     *//vector输出(2) (类似普通数组)*
>     for(auto&x:vi) {
>         cout << x << endl;
>     }
>
>     *//vector初始化*
>     vector<int> v0(5);*//(5)为容器的大小(容器内默认五个0)*
>     vector<int> v1(5, 1);*//容器内是五个1*
>     vector<int> v2{1, 2, 3};*//容器内是1,2,3*
>     vector<int> v3(v1); *//利用另一个数组初始化(五个1)*
>     vector<vector<int>> v4(2, vector<int>(8,3));
>     *//数组内部: 3 3 3 3 3 3 3 3*
>             *//3 3 3 3 3 3 3 3 (2.不理解 codex解决一下)*
>     auto v5 = vector(2,vector(8,3)); *//利用auto对多维vector的初始化*
>
>     *//如果对vector进行初始化就能直接对vector进行cin输入*
>     vector<int> v6(5);
>     for (auto&x:v0) {
>         cin >>x;
>     }
>
>     *//vector的不同于数组的高级运算*
>     *//1.赋值运算*
>     vector<int> k1{1, 2, 3};
>     vector<int> k2;
>     k1 = k2;
>     *//2.比较运算*
>     vector<int> k3{1, 2, 3};
>     k1 < k3;*//挨个比较数组各个元素的大小不同(字典序)*
>             *//提问codex1.这里k2为初始化数组内元素个数 如何跟k3比较？*
>     *//3.vector的成员函数*
>     vector<int> v{1, 2, 3};
>     cout << v.front() << endl; *//获取vector的第一个元素*
>     cout << v.back() << endl;  *//获取vector的最后一位元素*
>     cout << v.size() << endl;  *//获取vector的当前元素个数*
>     cout << v.empty() << endl; *//判断当前vector的元素是否为空*
>     v.clear();
>     v.push_back(4);
>     v.pop_back();
>     v.resize(3);
>     v.resize(5,1);
>
>     *//迭代器*
>     v.begin();
>     v.end();
>
>     *//一个数组*
>     *//1   2   3   4   5   6   7   8*
>     *//^               ^           ^*
>     *//v.begin()    v.begin+4()    v.end()*
>
>     for(auto iter = v.begin(); iter !=v.end();iter ++) {
>         *iter;*//遍历数组*
>     }
>
>     *//erase*
>     v.erase(v.begin());
>
>     vector<int> v{1, 2, 3, 4, 5};
>     v.erase(v.begin());
>
>     vector<int> v{1, 2, 3, 4, 5};
>     v.erase(v.begin() + 1,v.begin() + 3); *//擦除2,3（连续的元素） 提问codex:擦除范围是符合左闭右开区间吗？*
>
>     *//insert*
>     vector<int> v{1, 2, 3};
>     v.insert(v.begin(), 4);
>
>     vector<int> v{1, 2, 3};
>     v.insert(v.begin(), {4, 5, 6});
>
>     vector<int> v1{1, 2, 3};
>     vector<int> v2{4, 5, 6};
>     v1.insert(v1.end(), v2.begin(),v2.end());
> }
> ```

---

## 四、整理后的 Vector 完整代码

```cpp
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> vi;
    vector<double> vd;
    vector<vector<int>> vvi;

    vector<int> idx{10, 20, 30};
    cout << idx[0] << endl;
    cout << idx.at(0) << endl;

    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        vi.push_back(x);
    }

    for (auto& x : vi) cout << x << ' ';
    cout << endl;

    vector<int> v0(5);
    vector<int> v1(5, 1);
    vector<int> v2{1, 2, 3};
    vector<int> v3(v1);
    vector<vector<int>> v4(2, vector<int>(8, 3));
    auto v5 = vector(2, vector(8, 3));

    vector<int> v6(5);
    for (auto& x : v6) cin >> x;

    vector<int> k1{1, 2, 3};
    vector<int> k2;
    k1 = k2;
    vector<int> k3{1, 2, 3};
    cout << (k1 < k3) << endl;

    vector<int> v{1, 2, 3};
    cout << v.front() << endl;
    cout << v.back() << endl;
    cout << v.size() << endl;
    cout << v.empty() << endl;
    v.clear();
    v.push_back(4);
    v.pop_back();
    v.resize(3);
    v.resize(5, 1);

    vector<int> itv{1, 2, 3, 4, 5, 6, 7, 8};
    for (auto iter = itv.begin(); iter != itv.end(); iter++) {
        cout << *iter << ' ';
    }
    cout << endl;

    vector<int> e1{1, 2, 3, 4, 5};
    e1.erase(e1.begin());
    vector<int> e2{1, 2, 3, 4, 5};
    e2.erase(e2.begin() + 1, e2.begin() + 3);

    vector<int> i1{1, 2, 3};
    i1.insert(i1.begin(), 4);
    vector<int> i2{1, 2, 3};
    i2.insert(i2.begin(), {4, 5, 6});
    vector<int> i3{1, 2, 3};
    vector<int> i4{4, 5, 6};
    i3.insert(i3.end(), i4.begin(), i4.end());

    return 0;
}
```

---

## 五、今日踩坑与速查

### 今日踩坑

| 原写法或疑问 | 问题 | 正确理解 |
|---|---|---|
| 空 Vector 使用 `v[0]` | 空容器没有元素 | 先确定大小或 `push_back()` |
| `for(auto& x:v0)` 给 v6 输入 | 遍历了错误变量 | 应遍历 `v6` |
| `v.begin+4()` | `begin` 是成员函数 | `v.begin()+4` |
| `*iter;` | 取到了元素但没有使用 | `cout << *iter` |
| `erase(end())` | `end()` 不指向元素 | 删除末尾用 `erase(end()-1)` 或 `pop_back()` |
| B3849 输出循环使用 `N` | 取余结束后 `N==0` | 使用 `a.size()` |
| 每位输出 `endl` | 进制数被拆成多行 | 循环结束后统一换行 |
| `'A'+(char)(x-10)` | 最终结果仍参与整数运算 | `char('A'+x-10)` |

> [!success] 今日收获
> 学会了 Vector 的基本使用与位置规则，并在两道题中应用了旋转、倒序、字符映射和 `reverse()`。

## 🔗 关联

- [C++ 学科笔记入口](../../README.md)
- [B3688 源码](B3688_旋转排列.cpp)
- [B3849 源码](B3849_进制转换.cpp)
- [易错点总表](深坑！.md)
