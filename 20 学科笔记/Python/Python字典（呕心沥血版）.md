---
tags: [学科笔记, Python, 字典]
cssclasses: [cpp-learning-note]
更新: 2026-10-10
---

# Python 字典：当前基础与跨语言衔接

> [!note]
> 当前主线：变量与类型 → 输入输出 → 字符串 → 运算 → 判断 → 列表。列表的日常用法见第 8 节；循环与矩阵衔接见 [进度补齐](C、C++、Python对照与进度补齐.md)。每段 Python 代码块都是独立示例；标记 `python-error` 的块故意展示错误。列表扩展内容已整理，待独立练习。

## 1. 程序结构、注释与变量

| 内容 | Python 写法 | 含义 |
|---|---|---|
| 赋值 | `a = 10` | 让名称 a 指向整数对象 10 |
| 类型 | `type(a)` | 查看对象类型 |
| 注释 | `# 说明` | 到行尾都不执行 |
| 代码块 | 冒号与缩进 | 分支、循环内部通常缩进 4 个空格 |
| 大小写 | `a` 与 `A` | 两个不同的名称 |

Python 脚本可以直接执行顶层语句，不需要照搬 C / C++ 的 `int main()`、花括号和每行分号。三引号表示多行字符串，不能简单等同于 C 的多行注释。

```python
name = "reng9"
print(name)
number = 10
number = "10"  # 合法：名称重新绑定到字符串对象
print(type(number))  # <class 'str'>
```

C / C++ 中 `int a = 10;` 声明的是整数变量；其声明类型不会因再次赋值而变成字符串。Python 对象也有确定的类型，“动态类型”不等于“没有类型”。

## 2. 当前需要区分的类型

| 类型 | 示例 | 与 C / C++ 的区别 |
|---|---|---|
| `int` | `10`、`-3` | 整数可随数值扩大，受内存限制；不是固定 32 位 int |
| `float` | `2.5`、`1e3` | 常见实现使用双精度；仍有浮点误差 |
| `str` | `"A"`、`'+'`、`"你好"` | 单个字符仍是字符串；单双引号都可定义 str |
| `bool` | `True`、`False` | 首字母大写；C++ 是 `true/false` |
| `NoneType` | `None` | “暂无值”的对象；不是数字 0，也不是空字符串 |
| `list` | `[1, 2, 3]` | 可变序列；不是 C 的裸数组 |

Python 不提供与 C `char` 直接对应的单字符类型。C / C++ 的 `'+'` 是字符字面量，`"+"` 是字符串字面量；Python 两种引号得到的都是 str。

```python
print(type(10), type(2.5), type("+"))
print(int("12"))     # 12
print(float("2.5"))  # 2.5
print(str(12))       # 输出看起来仍是 12，但类型为 str
print(int(-3.8))     # -3，截掉小数部分，向 0 截断
```

`int("2.5")` 会抛出 `ValueError`，因为字符串不是整数表示；输入小数应使用 `float(input())`。`bool("False")` 为 True：非空字符串为真，不能这样解析用户输入的真假文字。

## 3. 输入：提示、读取与转换

```python
a = int(input("请输入第一个整数："))
b = int(input("请输入第二个整数："))
operator = input("请输入运算符：").strip()
print(a, b, operator)
```

以输入 `12` 为例：`input("提示")` 先输出提示，再读一行并返回 `"12"`；`int("12")` 得到 12；最后赋给 a。括号里的内容是传给函数的参数，内层函数先求值。

`input()` 去掉行尾换行，但保留其他空白；`.strip()` 去掉字符串两端空白。它通常读一整行，与 `scanf` / `cin >>` 按格式或空白分隔读取的行为不同。

```python
a, b = map(int, input("同一行输入两个整数：").split())
print(a + b)
```

输入 `10 20`：字符串 → `split()` 得到 `["10", "20"]` → `map(int, ...)` 逐个转换 → 解包给 a 和 b。`map` 返回可迭代对象，不是自动生成 list；若要保存全部数字，用 `list(map(int, input().split()))`。数量不是两个、或出现非整数文本，都会报错。

## 4. 输出、引号与转义

| 写法 | 行为 |
|---|---|
| `print(a)` | 输出对象的文字表示，默认换行 |
| `print(a, b)` | 输出两项，默认中间加空格 |
| `print(a, b, sep=",")` | 分隔符改为逗号 |
| `print(a, end="")` | 末尾不加换行 |
| `f"答案：{a}"` | 把表达式的值放进字符串 |
| `f"{a:.2f}"` | 以两位小数显示，不改变 a 本身 |

```python
print("let's go")  # 外面双引号，里面单引号
print('他说："你好"')
print("a\nb")      # a 和 b 分两行
print("a\tb")      # 制表符
print("C:\\Users") # 反斜杠要转义
print(r"C:\Users") # 原始字符串；不能以奇数个反斜杠结尾
value = 10 / 4
print(f"答案是：{value:.2f}")  # 答案是：2.50
```

原代码 `print("a \n b")` 中换行前后的空格也是内容，因此第二行 b 前仍有空格。

## 5. `+`、除法、幂与赋值

| 表达式 | 结果 | 说明 |
|---|---|---|
| `10 + 20` | `30` | 数值加法 |
| `"10" + "20"` | `"1020"` | 字符串拼接 |
| `[1, 2] + [3]` | `[1, 2, 3]` | 新列表；不逐元素求和 |
| `"答案" + 10` | TypeError | 需要显式 str 转换，或用 print / f-string |
| `7 / 2` | `3.5` | 真除法，两个整数也得到 float |
| `7 // 2` | `3` | 向负无穷取整 |
| `-7 // 2` | `-4` | 与 C / C++ 整数除法向 0 截断不同 |
| `-7 % 2` | `1` | 与除数同号或为 0；C / C++ 此例余数为 -1 |
| `2 ** 3` | `8` | 幂；`^` 是按位异或 |
| `2 ^ 3` | `1` | 不是乘方 |

先括号，再幂，再乘除取余，再加减；不确定时主动加括号。`-2 ** 2` 是 `-(2 ** 2)`，结果 -4；`(-2) ** 2` 是 4。

```python
number = 10
number += 5
print(number)  # 15
number -= 1   # Python 没有 C / C++ 的 ++ 或 -- 自增自减运算符
print(number)  # 14
```

`+=` 对数字可按 `a = a + b` 理解，但可变列表有重要区别：`items += other` 通常修改原列表，可能影响其他引用。见对照页。

## 6. 判断、缩进与逻辑

```python
score = 75
if score >= 90:
    print("优秀")
elif score >= 60:
    print("及格")
else:
    print("不及格")
print("判断结束")  # 已退回顶层，每次都执行
```

连续多个独立 if 会分别判断；`if / elif / else` 只执行第一个匹配分支。计算器运算符互斥时用后者更清楚。

| 需求 | Python | C / C++ |
|---|---|---|
| 相等 / 不等 | `==` / `!=` | 相同符号 |
| 与 / 或 / 非 | `and` / `or` / `not` | `&&` / `||` / `!` |
| 区间 | `0 <= x < 10` | `0 <= x && x < 10` |
| 是否包含 | `"ab" in text` | C 可查 strstr，C++ 可查 string.find |
| 没有结果 | `result is None` | 不把 None 机械替换为 0 或空指针 |

`==` 比较值，`is` 判断是否是同一个对象。一般数值和字符串比较用 `==`；检查 None 用 `is None` / `is not None`。

0、空字符串、空列表、None 为假；非空字符串 `"0"` 为真。`and` / `or` 会短路，并可能返回操作数本身，而不总是 bool。

```python
print(0 or 10)       # 10
print("yes" and 3)  # 3
```

### 与、或、非：先把条件拆成真假

| A | B | `A and B` | `A or B` | `not A` |
|---|---|---|---|---|
| False | False | False | False | True |
| False | True | False | True | True |
| True | False | False | True | False |
| True | True | True | True | False |

`and` 要两边都成立，`or` 至少一边成立，`not` 把真假反过来。这里表格的 A、B 是布尔值；前面“返回操作数”的规则仍然适用于一般对象。

比较运算通常先于 `not`，再到 `and`，最后 `or`。初学时把每个比较加括号，能直接看清条件分组。`not (year % 100 == 0)` 与 `year % 100 != 0` 等价。

```python
year = 2000
is_leap = ((year % 4 == 0) and (year % 100 != 0)) or (year % 400 == 0)
print(is_leap)  # True
print(not is_leap)  # False
```

闰年题完整规则：能被 4 整除且不能被 100 整除，或者能被 400 整除。仅写前半段会把 2000 年判错。推导、测试表和 `not` 写法见 [10月10日练习](代码/10月10日/10月10日的练习（输入、判断、闰年与列表）.md)。

## 7. 错误、异常与模块

| 异常 | 今天可能的触发方式 |
|---|---|
| `TypeError` | 字符串与数字直接相加 |
| `ValueError` | `int("abc")`、负数开实数平方根 |
| `ZeroDivisionError` | `/`、`//` 或 `%` 的除数为 0 |
| `NameError` | 分支都没赋值，却在顶层读取结果名称 |
| `IndentationError` | 缩进不符合代码块要求 |
| `AttributeError` | 导入自己的 math.py 后访问不存在的 math.sin |
| `IndexError` | 访问不存在的列表下标 |

异常处理是本次补充的保护机制，不视为你已练熟：

```python
try:
    number = int(input("请输入整数："))
except ValueError:
    print("输入必须是整数")
else:
    print(number)
```

```python
import math
print(math.sqrt(9))  # 3.0
print(math.log2(8))  # 3.0
```

`math` 是标准库模块，无需 pip 安装；`print`、`input`、`int`、`abs`、`round`、`sum` 是内置功能，无需 import。`#include` 提供 C / C++ 声明等预处理内容；Python `import` 会查找、加载并执行模块顶层代码，机制不同。

> [!warning]
> 别把脚本叫 math.py 再在同目录 import math。当前 `D:\Python\math.py` 已被导入路径检查识别为同名候选；请使用 calculator.py / math_demo.py 这样的名称。原文件这次保留未改。

更详细的数学用法见 [math 速查](math模块速查.md)，本次代码问题见 [深坑](深坑！.md)。

## 8. list 列表：口述总结归档

### 8.1 创建、读取与修改

列表是有顺序、可修改、允许重复元素的序列。用方括号创建；可以混合类型，但同一任务中的数据通常保持相同类型，便于计算和排序。

```python
shopping_list = ["键盘", "键帽"]
empty = []
numbers = list(range(1, 5))  # [1, 2, 3, 4]，range 的右端不包含
print(shopping_list[0])    # 键盘
print(shopping_list[-1])   # 键帽：最后一个元素
shopping_list[1] = "鼠标"
print(shopping_list)       # ['键盘', '鼠标']
print(numbers, empty)
```

| 元素 | 键盘 | 键帽 | 显示器 |
|---|---|---|---|
| 正向下标 | 0 | 1 | 2 |
| 负向下标 | -3 | -2 | -1 |

长度为 n 时，正向下标是 `0` 到 `n-1`，负向下标是 `-n` 到 `-1`。单个下标越界会抛 `IndexError`。空列表没有第一个或最后一个元素；先用 `if items:` 判断是否非空。

与 C 数组一样，Python 下标从 0 开始；Python 支持负下标，C / C++ 数组不因此允许访问 `a[-1]`。列表长度能变化，更接近 C++ `vector` 的使用场景；其元素保存的是对象引用，不能直接照搬 `vector<int>` 的内存模型。

### 8.2 增加元素：append、extend、insert

| 写法 | 用途 | 对原列表的影响 |
|---|---|---|
| `items.append(x)` | 末尾添加一个元素 | 长度加 1 |
| `items.extend(other)` | 把 other 中的元素逐个追加 | 长度增加所追加的元素数 |
| `items.insert(i, x)` | 在位置 i 前插入 x | 后续元素向后移动 |
| `items + other` | 拼接两个列表 | 产生新列表 |

```python
items = ["键盘", "键帽"]
items.append("显示器")
print(items)  # ['键盘', '键帽', '显示器']
items.extend(["鼠标", "耳机"])
items.insert(1, "鼠标垫")
print(items)  # ['键盘', '鼠标垫', '键帽', '显示器', '鼠标', '耳机']

a = [1, 2]
a.append([3, 4])
print(a)  # [1, 2, [3, 4]]：整张列表成为一个元素
b = [1, 2]
b.extend([3, 4])
print(b)  # [1, 2, 3, 4]：逐个添加
```

`extend("ab")` 会追加 `"a"` 和 `"b"`，因为字符串可以逐字符遍历；想追加整个字符串，应使用 `append("ab")`。`insert(0, x)` 插到开头，`insert(len(items), x)` 相当于末尾追加。

### 8.3 删除：按值、按下标与清空

| 写法 | 删除依据 | 返回值与注意事项 |
|---|---|---|
| `items.remove(x)` | 值 | 删除第一个等于 x 的元素；不存在时报 ValueError；返回 None |
| `items.pop()` | 最后一个位置 | 删除并返回最后一个元素；空列表时报 IndexError |
| `items.pop(i)` | 下标 | 删除并返回位置 i 的元素；越界时报 IndexError |
| `del items[i]` | 下标 | 删除语句；没有可接收的返回值 |
| `del items[start:stop]` | 一段位置 | 删除切片区间 |
| `items.clear()` | 所有元素 | 原列表变成空列表；返回 None |

```python
items = ["键盘", "键帽", "键盘", "显示器"]
items.remove("键盘")
print(items)  # ['键帽', '键盘', '显示器']，只删除第一个
last = items.pop()
print(last)   # 显示器
del items[0]
print(items)  # ['键盘']
items.clear()
print(items)  # []
```

`remove(1)` 表示找值 1，`pop(1)` 表示删下标 1。不能把“值”和“位置”混在一起。删除会让后面的元素前移；遍历同一列表时随意删除可能漏处理，初学时可先收集要保留的元素，再组成新列表。

### 8.4 长度、包含、查找与计数

```python
numbers = [10, 20, 10, 30]
print(len(numbers))        # 4
print(20 in numbers)       # True
print(99 not in numbers)   # True
print(numbers.index(10))   # 0：第一个匹配位置
print(numbers.count(10))   # 2
print(numbers.count(99))   # 0
if 99 in numbers:
    print(numbers.index(99))
else:
    print("没有找到 99")
```

`index(x)` 找不到会抛 ValueError，不会自动返回 -1。只关心是否存在时用 `in`；需要位置时再用 `index`。`len` 是内置函数，写 `len(items)`；`append` 等是列表方法，写 `items.append(x)`。

### 8.5 遍历：值、下标、下标加值

```python
items = ["键盘", "键帽", "显示器"]
for item in items:
    print(item)  # 只需要元素

for i in range(len(items)):
    print(i, items[i])  # 需要通过下标访问或修改

for i, item in enumerate(items):
    print(i, item)  # 同时取得下标与元素，下标默认从 0 开始
```

`for item in items` 每轮让 item 指向一个元素。对整数等不可变对象修改循环变量，不会自动写回列表；要修改原元素，通过下标赋值。

```python
numbers = [1, 2, 3]
for value in numbers:
    value += 1
print(numbers)  # [1, 2, 3]
for i in range(len(numbers)):
    numbers[i] += 1
print(numbers)  # [2, 3, 4]
```

### 8.6 切片：左端包含、右端不包含

格式是 `items[start:stop:step]`。省略 start 或 stop 可取到该方向的边界；省略 step 时为 1。普通列表切片产生新列表，属于浅拷贝。

```python
numbers = [10, 20, 30, 40, 50]
print(numbers[1:4])   # [20, 30, 40]
print(numbers[:3])    # [10, 20, 30]
print(numbers[2:])    # [30, 40, 50]
print(numbers[::2])   # [10, 30, 50]
print(numbers[::-1])  # [50, 40, 30, 20, 10]
print(numbers[1:99])  # [20, 30, 40, 50]，终点超范围会截断
```

单个下标越界报错，切片边界超范围通常可以截断；步长不能为 0。`[::-1]` 产生反转后的新列表，`reverse()` 则修改原列表。

### 8.7 排序与反转

```python
numbers = [3, 1, 2]
ascending = sorted(numbers)
print(ascending)  # [1, 2, 3]
print(numbers)    # [3, 1, 2]，原列表保持原顺序
numbers.sort(reverse=True)
print(numbers)    # [3, 2, 1]，原地降序排序
numbers.reverse()
print(numbers)    # [1, 2, 3]，只反转当前顺序
```

`sort()` 原地排序并返回 None；`sorted()` 返回新列表。`reverse()` 只翻转当前顺序，不保证变成升序或降序。混合的字符串与整数通常不能直接排序，例如 `[1, "2"]` 会导致 TypeError。

> [!warning]
> `append`、`extend`、`insert`、`remove`、`clear`、`sort`、`reverse` 都修改原列表并返回 None。写 `items = items.append(x)` 或 `items = items.sort()`，会让 items 最后指向 None。直接调用方法；只有 `pop()` 等确实返回所需结果时才接收。

### 8.8 输入多个元素：input → split → 转换 → list

```python
text = input("输入空格分隔的整数：")
parts = text.split()
numbers = list(map(int, parts))
print(numbers)
print(sum(numbers))
```

输入 `10 20 30` 的过程：

| 步骤 | 对象 | 含义 |
|---|---|---|
| `input()` | `"10 20 30"` | 一整行字符串 |
| `.split()` | `["10", "20", "30"]` | 按空白分成字符串列表 |
| `map(int, parts)` | 可迭代对象 | 迭代时逐个转为整数 |
| `list(...)` | `[10, 20, 30]` | 收集成整数列表 |

熟悉后可以写 `numbers = list(map(int, input().split()))`。非整数文本会在转换时抛 ValueError；输入空白行会得到空列表。不要把变量命名成 `list`，否则会遮住内置类型，后续 `list(...)` 可能无法调用。

### 8.9 赋值与复制

```python
a = [1, 2]
b = a
b.append(3)
print(a)  # [1, 2, 3]：a、b 指向同一张列表

c = a.copy()  # 也可以写 c = a[:]
c.append(4)
print(a)  # [1, 2, 3]
print(c)  # [1, 2, 3, 4]
```

`b = a` 没有复制列表。C++ 的普通 `vector<int> b = a;` 会复制元素，Python 的这句只为同一个对象增加一个名称。`copy()` 和 `[:]` 只复制外层；嵌套列表的内层对象仍可能共享。二维列表与共享行的具体例子见 [三语言对照](C、C++、Python对照与进度补齐.md)。

### 8.10 学习顺序与当天作业

先练创建、读取、修改、append、remove、pop、len 和遍历；再练切片、排序、复制、整行输入。当前 `list.py` 实际只涉及创建列表和 append，其余是本次补充，不能据此认定已掌握。

当天购物清单的逐步状态、完整演示和练习见 [10月10日练习](代码/10月10日/10月10日的练习（输入、判断、闰年与列表）.md)。参考：[Python 官方列表教程](https://docs.python.org/3.14/tutorial/datastructures.html#more-on-lists)、[序列与可变列表](https://docs.python.org/3.14/library/stdtypes.html#sequence-types-list-tuple-range)、[内置函数 input / list / sorted](https://docs.python.org/3.14/library/functions.html)。
