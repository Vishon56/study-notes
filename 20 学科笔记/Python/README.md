---
tags: [学科笔记, Python, MOC]
类型: 索引
更新: 2026-10-10
---

# Python 学科笔记

> 从已有的 C / C++ 基础迁移到 Python。语法相似不代表行为相同；先认概念，再核对三门语言各自的规则。

## 核心入口

- [Python字典（呕心沥血版）](Python字典（呕心沥血版）.md)：变量、类型、输入输出、字符串、运算、逻辑判断、模块，以及完整 list 用法总结。
- [C、C++、Python 对照与进度补齐](C、C++、Python对照与进度补齐.md)：三者关系，以及循环、列表、矩阵、分组、筛选、字符串的迁移。
- [math 模块速查](math模块速查.md)：回应源码中的补充要求，覆盖 Python 3.14 的 57 个公开函数和 5 个常量，分清常用与进阶。
- [深坑！](深坑！.md)：本次代码问题和跨语言容易混淆的行为。
- [10月9日的练习（基础语法与计算器）](代码/10月9日/10月9日的练习（基础语法与计算器）.md)：原代码分析、整理版与执行过程。
- [10月10日的练习（输入、判断、闰年与列表）](代码/10月10日/10月10日的练习（输入、判断、闰年与列表）.md)：今天新增 4 份作业，补齐 BMI 输入约定、条件边界、完整闰年逻辑与购物清单状态。
- [学习日报](学习日报.md)：范围与验证记录。

## 进度的含义

这里只确认代码和笔记覆盖范围，不根据一次练习推断“已经掌握”。

| 层级 | 内容 | 状态 |
|---|---|---|
| Python 源码已涉及 | 变量、字符串、`print`、转义、`input`、`int`、`float`、`str`、算术、if / else、and、列表创建与 append | 已归档，需练习验证 |
| 10月10日补充 | 完整闰年条件、or / not、BMI 单位与正值检查；列表增删改查、遍历、切片、排序、复制和整行输入 | 已补解析与示例，待独立练习 |
| 源码注释要求 | `import math`、`sin`、`log2` 与其他 math 函数 | 已补参考，不要求一次记完 |
| 从 C / C++ 衔接 | 循环、列表、下标、二维结构、区间、分组、筛选、去重、字符串操作 | 已补笔记，Python 待练习 |
| 暂未展开 | 自定义函数、递归、类、指针专题、文件、爬虫、第三方库 | 不标为已学 |

## 建议阅读顺序

1. 先读当日练习，走通 BMI、49 / 50 边界、1900 / 2000 闰年和购物清单变化；回顾计算器错误路径。
2. 查字典中自己略过的输入、类型和运算规则。
3. 对照页按“循环 → 列表 → 字符串 → 二维结构 → 已学算法模型”迁移。
4. math 先学常用组，其余遇到需求再查。

## 原始代码与归档

- 学习工作目录：`D:\Python`。
- 截至 2026-10-10，共扫描 8 个 `.py` 文件：昨天 4 个，今天新增 4 个；`__pycache__` 是缓存，不作为源码课题归档。
- `代码/10月9日/原始/` 保存 4 个源文件的字节一致副本，包括临时文件；不要将其中的 `math.py` 当作标准库导入。
- `代码/10月10日/原始/` 保存 BMI_Beta.py、switch_1.py、switch_2.py、list.py 的字节一致副本。今日整理版放在当日练习笔记中，源文件未覆盖。
- [calculator_checked.py](代码/10月9日/calculator_checked.py) 是独立整理版；接受整数，除法结果可以是小数。
- [bridge_examples.py](代码/10月9日/bridge_examples.py) 是进度衔接示例，可运行观察结果。

## 相关课程

- [C 语言课程](../C语言/README.md)
- [C++ 课程](../C++/README.md)

## 官方依据

- [Python 教程：基础](https://docs.python.org/3.14/tutorial/introduction.html)
- [控制流](https://docs.python.org/3.14/tutorial/controlflow.html)、[数据结构](https://docs.python.org/3.14/tutorial/datastructures.html)
- [内置函数](https://docs.python.org/3.14/library/functions.html)、[内置类型](https://docs.python.org/3.14/library/stdtypes.html)
- [模块](https://docs.python.org/3.14/tutorial/modules.html)、[math](https://docs.python.org/3.14/library/math.html)

文档范围固定为 Python 3.14；本次验证使用本机 `D:\msys2\mingw64\bin\python.exe`（3.14.6）。`py` 默认指向另一套 3.15 解释器，不把它们视为同一个运行环境。
