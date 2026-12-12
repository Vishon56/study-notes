---
tags: [学科笔记, Python, math, 速查]
更新: 2026-10-09
---

# math 模块速查（Python 3.14）

> 回应 `D:\Python\math.py` 中“codex 帮我补齐 python 官方文档库里的 math 函数”的注释。按 [官方 math 文档](https://docs.python.org/3.14/library/math.html) 整理，并与本机 3.14.6 的公开成员核对：57 个函数、5 个常量。下表是参考目录，不代表已学完全部函数。

## 先会导入与调用

```python
import math
print(math.sin(1))   # 1 是弧度，不是 1 度
print(math.log2(8))  # 3.0
print(math.sqrt(9))  # 3.0
```

`math` 是标准库，无需 pip。脚本请命名为 math_demo.py 等；当前原文件 math.py 与库同名，会成为同目录导入候选。`import math` 之后写 `math.sin(...)`；若用 `from math import sin`，则直接写 `sin(...)`。初学保留模块前缀，来源更清楚。

## 常用组：先记这些

| 函数 | 用途与示例 | 边界 |
|---|---|---|
| `sqrt(x)` | 平方根；sqrt(9) → 3.0 | 实数范围 x≥0 |
| `isqrt(n)` | 精确整数平方根；isqrt(10) → 3 | 非负整数，适合大整数 |
| `ceil(x)` | 向上取整；ceil(-3.8) → -3 | 不是向 0 截断 |
| `floor(x)` | 向下取整；floor(-3.8) → -4 | 对应 // 的取整方向 |
| `trunc(x)` | 去掉小数部分；trunc(-3.8) → -3 | 向 0 截断 |
| `fabs(x)` | 绝对值；fabs(-3) → 3.0 | 内置 abs(-3) 则得到整数 3 |
| `pow(x,y)` | 幂；pow(2,3) → 8.0 | 转为浮点；整数幂优先 ** |
| `log(x,base)` | log(8,2) → 3.0；省略底数为自然对数 | x>0，底数>0且不为1 |
| `log2(x)` | 以 2 为底；log2(8) → 3.0 | x>0 |
| `log10(x)` | 以 10 为底；log10(100) → 2.0 | x>0 |
| `sin(x)` | 正弦 | 输入弧度 |
| `cos(x)` | 余弦 | 输入弧度 |
| `tan(x)` | 正切 | 奇点附近注意误差与定义域 |
| `radians(x)` | 度转弧度；radians(180) → π | 转换角度单位 |
| `degrees(x)` | 弧度转度；degrees(π) → 180.0 | 转换角度单位 |
| `gcd(*integers)` | 最大公约数；gcd(12,18) → 6 | 接受整数，可多个 |
| `lcm(*integers)` | 最小公倍数；lcm(12,18) → 36 | 有 0 则结果 0 |
| `factorial(n)` | 阶乘；factorial(5) → 120 | 非负整数，5.0 不可用 |
| `comb(n,k)` | 组合；comb(5,2) → 10 | 非负整数，不考虑顺序 |
| `perm(n,k)` | 排列；perm(5,2) → 20 | 非负整数，考虑顺序；省略 k 为 n! |
| `hypot(*coordinates)` | 向量长度；hypot(3,4) → 5.0 | 可多个坐标 |
| `dist(p,q)` | 点间距离；dist([0,0],[3,4]) → 5.0 | 两个点维度一致 |
| `isclose(a,b,...)` | 近似相等 | 相对容差和绝对容差 |

数学表达式：`math.sin(math.radians(30))` 约等于 0.5；浮点计算通常不能要求其结果与理论值逐位一致。

```python
import math
print(math.isclose(0.1 + 0.2, 0.3))  # True
print(math.isclose(1e-12, 0.0, abs_tol=1e-9))  # True
```

近似相等按 `abs(a-b) <= max(rel_tol*max(abs(a),abs(b)), abs_tol)` 判断，默认 rel_tol=1e-9、abs_tol=0.0；接近零时通常需要设合适的绝对容差。

## 其余函数：按需要查

以下和上一组一起构成完整公开函数目录，难度高的可以跳过。

| 函数 | 含义 / 参数重点 |
|---|---|
| `cbrt(x)` | 实数立方根；支持负数，cbrt(-8) 约为 -2 |
| `exp(x)` | e 的 x 次幂 |
| `exp2(x)` | 2 的 x 次幂 |
| `expm1(x)` | e 的 x 次幂减 1，改善 x 接近 0 时精度 |
| `log1p(x)` | ln(1+x)，改善 x 接近 0 时精度；x>-1 |
| `fmod(x,y)` | 浮点余数，符号随被除数；fmod(-7,2) → -1.0 |
| `remainder(x,y)` | IEEE 余数：x−n*y，n 为最近整数、平局取偶；不同于 % |
| `modf(x)` | 返回（小数部分，整数部分），两者都是 float，符号随 x |
| `fma(x,y,z)` | 融合乘加，整体只舍入一次；3.13 新增 |
| `copysign(x,y)` | 取 x 的绝对值，使用 y 的符号 |
| `frexp(x)` | 返回 (m,e)，使 x=m*2**e；用于浮点分解 |
| `ldexp(x,i)` | x*2**i，与 frexp 配套 |
| `nextafter(x,y,steps=1)` | 从 x 朝 y 移动若干个浮点表示步长 |
| `ulp(x)` | x 最低有效位对应的浮点间隔 |
| `isfinite(x)` | 既不是无穷，也不是 NaN |
| `isinf(x)` | 是否正 / 负无穷 |
| `isnan(x)` | 是否 NaN；不能用 x == math.nan 判断 |
| `fsum(iterable)` | 更准确地求浮点总和 |
| `prod(iterable,start=1)` | 元素乘积；空序列返回 start |
| `sumprod(p,q)` | 对应元素乘积之和；两序列长度须相同，3.12 新增 |
| `asin(x)` | 反正弦，返回弧度；-1≤x≤1 |
| `acos(x)` | 反余弦，返回弧度；-1≤x≤1 |
| `atan(x)` | 反正切，返回弧度 |
| `atan2(y,x)` | 按 y、x 的符号区分象限；参数顺序是 y 在前 |
| `sinh(x)` | 双曲正弦 |
| `cosh(x)` | 双曲余弦 |
| `tanh(x)` | 双曲正切 |
| `asinh(x)` | 反双曲正弦 |
| `acosh(x)` | 反双曲余弦；x≥1 |
| `atanh(x)` | 反双曲正切；-1<x<1 |
| `erf(x)` | 误差函数，概率与统计计算中使用 |
| `erfc(x)` | 互补误差函数，改善特定范围精度 |
| `gamma(x)` | Γ 函数，正整数满足 gamma(n)=(n−1)! |
| `lgamma(x)` | ln(abs(gamma(x))) |

## 五个常量

| 名称 | 含义 |
|---|---|
| `math.pi` | π |
| `math.e` | 自然对数底数 e |
| `math.tau` | 2π |
| `math.inf` | 正无穷；负无穷可写 -math.inf |
| `math.nan` | 非数值；用 math.isnan 检查 |

## 内置函数与 math 的区别

| 写法 | 所属 | 关键差别 |
|---|---|---|
| `abs(-3)` | 内置 | 结果为 int 3；也支持复数模长 |
| `round(2.5)` | 内置 | 为 2，精确中点选偶数；不是一律“四舍五入” |
| `round(3.5)` | 内置 | 为 4；浮点表示还会影响小数位舍入 |
| `sum([1,2,3])` | 内置 | 求和；不要用 sum 命名变量覆盖它 |
| `pow(2,3)` / `2**3` | 内置 / 运算符 | 整数参数的非负整数幂可保持 int |
| `pow(2,3,5)` | 内置 | 模幂，结果 3 |
| `math.pow(2,3)` | math | 结果 float 8.0，不接受第三个模数参数 |

## 与 C / C++ 的对应

C 常用 `<math.h>`，C++ 常用 `<cmath>` 及 std 前缀；Python 用 import math。sin / cos 的弧度约定一致，但接口与返回规则不能一概替换。

特别注意：C / C++ 的整数除法向 0 截断，Python `//` 向负无穷取整；Python `%`、math.fmod、math.remainder 三者也不同。C / C++ round 与 Python round 在中点规则上不同。math 多数函数返回 float，但 factorial / gcd / lcm / comb / perm / isqrt / ceil / floor / trunc 等并不是这个统一规则。

math 主要处理实数；`math.sqrt(-1)` 会抛 ValueError，需要复数计算时才考虑 cmath。定义域错误通常抛 ValueError，过大的浮点结果可能抛 OverflowError。不要把标准库异常理解为编译错误。

参考：[math 官方文档](https://docs.python.org/3.14/library/math.html)、[内置函数](https://docs.python.org/3.14/library/functions.html)。
