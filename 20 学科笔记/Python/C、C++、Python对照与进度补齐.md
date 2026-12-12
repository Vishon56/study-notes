---
tags: [学科笔记, Python, C语言, Cpp, 对照]
cssclasses: [cpp-learning-note]
更新: 2026-10-09
---

# C、C++、Python：关系与进度补齐

> [!note]
> 依据当前 C / C++ README、字典和实际练习补齐。C++ 已涉及循环、二维数组、vector、分组筛选、两层可达和 C 风格字符串；下文是这些概念在 Python 中的写法，均标为“补充，待练习”，不代表已掌握。自定义函数、递归和类不在本轮主线。

## 1. 三者是什么关系

C、C++、Python 是三门独立语言。C++ 在 C 基础上发展，保留许多 C 风格写法，也增加了类型、容器和编程机制；它并不保证所有合法 C 程序都能原样作为 C++ 编译。Python 不是 C++ 的“简写版”，需要按它自己的类型和运行规则理解。

| 维度 | C | C++ | Python |
|---|---|---|---|
| 常见源文件 | `.c` | `.cpp` | `.py` |
| 当前学习入口 | gcc、main | g++、main | Python 解释器运行脚本 |
| 类型 | 静态类型 | 静态类型，auto 也有确定类型 | 动态类型，对象有类型 |
| 代码块 | `{}` | `{}` | 冒号与缩进 |
| 输出 | printf | cout；也可用 printf | print |
| 输入 | scanf / fgets | cin / getline；也可用 scanf | input 后按需转换 |
| 常见序列 | 数组 | 数组、vector、string | list、str |
| 单字符 | char | char | 长度为 1 的 str |
| 内存管理 | 手动管理动态分配 | 可手动，常用容器 / RAII 管理 | 常见对象由运行时管理 |

编译和解释是实现方式，不是绝对语言属性。常见 C / C++ 工具先编译再运行；常见 CPython 会先编译成字节码再解释执行，所以可能出现 `__pycache__`。

> [!warning]
> `D:\Clang\Demo.cpp` 使用 printf / scanf，是“C 风格代码放在 C++ 文件中”；后缀和实际编译命令决定这次按哪门语言规则处理。cout / cin / vector 属于 C++，不能叫“C 的 cout”。

## 2. 同一个加法程序，三种写法

这些示例假设输入是有效整数。C 与 C++ 对输入失败的检查机制不同。

```c
#include <stdio.h>
int main(void) {
    int a, b;
    if (scanf("%d %d", &a, &b) != 2) return 1;
    printf("答案：%d\n", a + b);
    return 0;
}
```

```cpp
#include <iostream>
int main() {
    int a, b;
    if (!(std::cin >> a >> b)) return 1;
    std::cout << "答案：" << a + b << '\n';
    return 0;
}
```

```python
a, b = map(int, input("输入两个整数：").split())
print(f"答案：{a + b}")
```

C 的 scanf 需要目标地址 `&a`，C++ 的 cin 不需要手写地址符号；Python 的 input 返回新读取的字符串，经过转换后赋给名称。

## 3. 循环：迁移已有的 for / while

| 需求 | C / C++ | Python |
|---|---|---|
| 0 到 n-1 | `for (int i=0; i<n; ++i)` | `for i in range(n):` |
| 从 a 到 b-1 | `for (int i=a; i<b; ++i)` | `for i in range(a, b):` |
| 每次加 2 | `i += 2` | `range(a, b, 2)` |
| 倒序到 0 | `for (int i=n-1; i>=0; --i)` | `range(n-1, -1, -1)` |
| 条件循环 | `while (条件)` | `while 条件:` |
| 跳出 / 跳过 | break / continue | 相同关键词 |

range 是可迭代的整数范围，不是列表；终点不包含在内。`range(5)` 依次给出 0、1、2、3、4。Python 没有直接的 do while，可用 while True 加条件 break。

```python
items = [10, 20, 30]
for value in items:
    print(value)
for index, value in enumerate(items):
    print(index, value)
for i in range(len(items) - 1, -1, -1):
    print(items[i])
```

Python 的 `for value in items` 中 value 每轮绑定到元素对象；对整数执行 `value += 1` 不会写回列表。C++ `for (auto& value : v)` 则能通过引用修改元素。Python 要改原整数列表，用 `items[i] += 1`。

## 4. list 与数组 / vector：操作对照

Python list 保存对象引用，可放不同类型。概念上像可增长序列，但不能假设它像 `vector<int>` 一样存放连续的整数值。

| 操作 | C 数组 | C++ vector | Python list |
|---|---|---|---|
| 五个 0 | `int a[5]={0};` | `vector<int> v(5);` | `[0] * 5` |
| 末尾追加 | 自行维护容量与长度 | `v.push_back(x)` | `items.append(x)` |
| 末尾删除 | 自行维护逻辑长度 | `v.pop_back()` | `items.pop()`，返回删除值 |
| 元素个数 | 另记长度，sizeof 有适用范围 | `v.size()` | `len(items)` |
| 判空 | 判断逻辑长度 | `v.empty()` | `not items` |
| 首尾 | `a[0]` / `a[n-1]` | `v.front()` / `v.back()` | `items[0]` / `items[-1]` |
| 删下标 i | 手动移动 | `v.erase(v.begin()+i)` | `del items[i]` / `items.pop(i)` |
| 插入到 i | 手动移动 | `v.insert(v.begin()+i,x)` | `items.insert(i,x)` |
| 追加多个 | 手动复制 | insert 一段区间 | `items.extend(other)` |
| 排序 / 逆序 | 写算法或用库 | sort / reverse | `items.sort()` / `items.reverse()` |

空列表上访问首尾或 pop 会报错。`remove(x)` 删除第一个等于 x 的元素，不是删除下标 x。

```python
items = [1, 2, 3]
items.append(4)
items.insert(1, 9)
del items[1:3]
print(items)  # [1, 3, 4]
items.extend([5, 6])
print(items.pop())  # 6
print(items)        # [1, 3, 4, 5]
```

没有常用的 list.resize 方法：缩小可用 `del items[n:]`，扩大可用 `items.extend([0] * (n - len(items)))`，应先确定 n 不小于当前长度。

### 下标与半开区间

长度 n 的正向有效下标是 `0..n-1`；`items[-1]` 表示最后一个元素。Python 负下标是合法功能，C / C++ 不能据此访问数组 `a[-1]`。

`items[start:stop:step]` 是切片；stop 不包含。单个下标越界抛 IndexError，切片终点越界通常会被截到可用范围。步长不能为 0。

```python
items = [10, 20, 30, 40, 50]
print(items[1:4])  # [20, 30, 40]
print(items[::-1]) # [50, 40, 30, 20, 10]，新列表
print(items[1:99]) # [20, 30, 40, 50]
```

### 赋值、复制和原地修改

```python
a = [1, 2]
b = a
b.append(3)
print(a)  # [1, 2, 3]：a 与 b 指向同一个列表
c = a.copy()
c.append(4)
print(a)  # [1, 2, 3]：外层列表已独立
```

C++ 普通 `vector<int> b = a;` 复制元素；Python `b = a` 只增加同一个对象的名称。`copy()` / `a[:]` 是浅拷贝，嵌套列表里的内层对象仍可能共享。

`a = a + [4]` 产生新列表再重新绑定 a；`a += [4]` 修改原列表。`a.sort()` 原地排序并返回 None，`sorted(a)` 返回新列表；不能写 `a = a.sort()`。

同类型且元素可比较时，列表按字典序比较，例如 `[1, 2] < [1, 3]` 为 True；列表 + 是拼接。混合不可比较的元素可能抛 TypeError。

## 5. 二维结构、矩阵与复制边界

```python
rows, cols = 2, 3
matrix = [[0] * cols for _ in range(rows)]
matrix[0][0] = 9
print(matrix)  # [[9, 0, 0], [0, 0, 0]]
```

这是列表推导式：“每次生成一份新行，再放入外层列表”。`_` 是惯用的“不需要这个循环值”的变量名。不要写 `[[0] * cols] * rows`，它会重复引用同一行，改一行影响其他行。

已有的矩阵主题可以按以下规则迁移；所有矩阵示例假定形状满足要求。

| 模型 | Python 迁移规则 |
|---|---|
| 矩阵输入 | 每行 `list(map(int, input().split()))` |
| 边缘和 | 判断 `i == 0 or i == r-1 or j == 0 or j == c-1` |
| 鞍点 | 先找一行最大值，再核对是否为所在列最小值，按题目定义处理相等 |
| 转置 | 原来的 `A[i][j]` 写到 `T[j][i]` |
| 顺时针旋转 | r×c 输入写到 c×r 输出的 `R[j][r-1-i]` |
| 矩阵乘法 | A 的列数必须等于 B 的行数；用 i/j/k 累加 `A[i][k]*B[k][j]` |
| 邻域模糊 | 读原矩阵 A、写新矩阵 B，避免原地修改污染后续计算 |

```python
matrix = [[1, 2, 3], [4, 5, 6]]
r, c = len(matrix), len(matrix[0])
transpose = [[0] * r for _ in range(c)]
rotated = [[0] * r for _ in range(c)]
for i in range(r):
    for j in range(c):
        transpose[j][i] = matrix[i][j]
        rotated[j][r - 1 - i] = matrix[i][j]
print(transpose)  # [[1, 4], [2, 5], [3, 6]]
print(rotated)    # [[4, 1], [5, 2], [6, 3]]
```

`[row[:] for row in matrix]` 能独立复制当前二维数值列表的各行；`matrix.copy()` 只复制外层。已学五点均值模糊若要求非负整数四舍五入，可沿用 `(total + 2) // 5`；不能直接换成 round 并假设规则相同。

## 6. 字符串：不再手动管理终止符

| C 风格需求 | C / C++ 已见写法 | Python |
|---|---|---|
| 长度 | strlen | `len(text)` |
| 复制 | strcpy | 字符串不可变；`b = a` 足以共享读取 |
| 拼接 | strcat | `a + b`，得到新字符串 |
| 值比较 | strcmp | `==`、`<`、`>` |
| 是否包含 | strstr 返回位置指针 / 空指针 | `sub in text` 返回 bool |
| 查位置 | strstr 后换算位置 | `text.find(sub)` 返回下标或 -1 |
| 分割 | strtok | `text.split()`，生成新列表，不修改 text |
| 转数值 | atoi / atof 等 | `int(text)` / `float(text)`，失败抛异常 |

Python str 不靠用户添加 `\0` 判断结尾。`len("a\0b") == 3`：中间的空字符也是内容。len 按 Unicode 码点计数，不等同于 UTF-8 字节数或所有情况下肉眼看到的字符数。

```python
text = "abcd"
print(text[0], text[-1], text[1:3])  # a d bc
print(text.find("bc"))  # 1
print(text.find("xy"))  # -1
print("bc" in text)     # True
new_text = "X" + text[1:]
print(text, new_text)   # abcd Xbcd
```

`text[0] = "X"` 会报错，因为字符串不可变。C 的字符数组通常可以改元素，C++ std::string 也可修改元素；不可把这些行为照搬到 str。

尤其不要写 `if text.find(sub):`：找到在下标 0 时是假，没找到的 -1 却是真。判断包含用 `if sub in text:`，判断位置用 `index != -1`。

## 7. 将已学算法模型迁移过来

### 除 2 取余与倒序输出

```python
number = 41  # 本例范围：非负整数
digits = []
if number == 0:
    digits.append(0)
while number != 0:
    digits.append(number % 2)
    number //= 2
print("".join(str(digit) for digit in reversed(digits)))  # 101001
```

与 C 的 arr/index 模型相同，append 省去手动管理“下一个空位”。这里必须 `//=`；写 `/=` 会得到小数，破坏整数转换算法。join 在字符串之间连接内容，reversed 产生反向迭代。`bin(41)` 是直接功能，返回 `"0b101001"`，不能替代你练习算法的过程。

### 候选下标与未找到

```python
cards = [8, 3, 5]
minimum = 4
chosen = None
for i, value in enumerate(cards):
    if value >= minimum:
        if chosen is None or value < cards[chosen]:
            chosen = i
if chosen is not None:
    print(cards.pop(chosen))  # 5
else:
    print("没有可选项")
```

从 C++ 的 `index = -1` 迁移时必须先判断“是否找到”。Python 的 `cards[-1]` 真的会取最后一个元素，用 None 更容易避免误取；找最大候选时把比较改为 `>`，并保留“无候选”的独立分支。轮流模拟可继续用 `turn`、当前总和、候选状态，不必复制两套回合代码。

### 分组、区间删除与两层退出

```python
items = [1, 2, 3, 4, 5, 6]
k = 3
groups = [items[start::k] for start in range(k)]
print(groups)  # [[1, 4], [2, 5], [3, 6]]
del items[1:3]  # 删除原下标 1、2；左闭右开
print(items)    # [1, 4, 5, 6]
```

切片把“外层选组、内层每次加 k”的过程缩短了；理解索引后再用。Python break 也只退出当前一层循环。退出双层枚举可以保持 found 标记，内层 break 后在外层检查 found 再 break。

数位还原仍是 `number = number * 10 + digit`。枚举连续区间保持 `[i,j)` 与 `j <= len(items)`；列表删除会改变后续下标，不应在普通正向遍历时随意删除。

### 不规则二维结构与两层可达

```python
urls = [[2, 3], [3], []]  # 第 1 页链接 2、3；页号从 1 起
visited = set()
for page in urls[0]:
    visited.add(page)
    for next_page in urls[page - 1]:
        visited.add(next_page)
print(sorted(visited))  # [2, 3]
```

保留“页号减 1 才是下标”的规则。set 用于去重；本例先把直接链接加入，再遍历第二次点击。不要用 visited 判断来跳过仍须展开的直接链接，否则可能漏掉第二层。输入页号应保证在合法范围。

## 8. 只作补充的 tuple / dict / set

| 容器 | 示例 | 当前用途 |
|---|---|---|
| list | `[1, 2]` | 有顺序、可修改的序列 |
| tuple | `(1, 2)` | 不可修改元素绑定的序列；单元素写 `(1,)` |
| dict | `{"name": "reng9"}` | 键对应值；今天源码未使用 |
| set | `{1, 2}` 或空集 `set()` | 去重与成员判断；空 `{}` 是 dict |

这些是迁移时的小参考，先练 list。tuple 内若含可变对象，对象自身仍可改变，不等于“深度不可变”。

## 9. 建议自测（先不看答案）

1. 解释 `-7 / 2`、`-7 // 2`、`-7 % 2` 与 C / C++ 整数运算的差异。
2. 解释为什么 b = a 后 append 会影响 a，而 vector 的普通复制不会。
3. 把已学的矩阵乘法写成 Python，并用 2×3 与 3×2 的矩阵验证。
4. 用 Python 写一次候选最小值或分组题，确认下标 0、无候选、空列表这些边界。

参考：[Python 控制流](https://docs.python.org/3.14/tutorial/controlflow.html)、[数据结构](https://docs.python.org/3.14/tutorial/datastructures.html)、[内置类型](https://docs.python.org/3.14/library/stdtypes.html)。
