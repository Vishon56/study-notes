"""C / C++ 已学概念在 Python 中的迁移示例；每段可以单独阅读。"""

import math

# 1. 类型、除法与浮点
assert "10" + "20" == "1020"
assert 7 / 2 == 3.5 and -7 // 2 == -4 and -7 % 2 == 1
assert int(-3.8) == -3 and math.floor(-3.8) == -4
assert round(2.5) == 2 and round(3.5) == 4
assert math.isclose(0.1 + 0.2, 0.3)
assert math.isclose(math.sin(math.radians(30)), 0.5)
print("数值与类型：通过")

# 2. 范围、复制、拼接和原地修改
assert list(range(2, -1, -1)) == [2, 1, 0]
a = [1, 2]
b = a
b.append(3)
assert a == [1, 2, 3]
c = a.copy()
c.append(4)
assert a == [1, 2, 3]
a += [4]
assert b == [1, 2, 3, 4]
a = a + [5]
assert b == [1, 2, 3, 4]
print("列表赋值与复制：通过")

# 3. 二维初始化、转置和旋转
matrix = [[0] * 3 for _ in range(2)]
matrix[0][0] = 9
assert matrix[1][0] == 0
matrix = [[1, 2, 3], [4, 5, 6]]
r, c = len(matrix), len(matrix[0])
transpose = [[0] * r for _ in range(c)]
rotated = [[0] * r for _ in range(c)]
for i in range(r):
    for j in range(c):
        transpose[j][i] = matrix[i][j]
        rotated[j][r - 1 - i] = matrix[i][j]
assert transpose == [[1, 4], [2, 5], [3, 6]]
assert rotated == [[4, 1], [5, 2], [6, 3]]
print("矩阵转置：", transpose)
print("矩阵旋转：", rotated)

# 4. 矩阵乘法：A 为 2×3，B 为 3×2，结果为 2×2
left = [[1, 2, 3], [4, 5, 6]]
right = [[7, 8], [9, 10], [11, 12]]
result = [[0] * 2 for _ in range(2)]
for i in range(2):
    for j in range(2):
        for k in range(3):
            result[i][j] += left[i][k] * right[k][j]
assert result == [[58, 64], [139, 154]]
print("矩阵乘法：", result)

# 5. 字符串包含和查位置
text = "abcd"
assert text.find("ab") == 0 and text.find("xy") == -1
assert "ab" in text and "xy" not in text
assert len("a\0b") == 3
assert "X" + text[1:] == "Xbcd" and text == "abcd"
print("字符串查找：通过")

# 6. 除 2 取余，输入域为非负整数；覆盖 0 与普通值
for original, expected in [(0, "0"), (1, "1"), (41, "101001")]:
    number = original
    digits = []
    if number == 0:
        digits.append(0)
    while number != 0:
        digits.append(number % 2)
        number //= 2
    binary = "".join(str(digit) for digit in reversed(digits))
    assert binary == expected
    print(f"{original} 的二进制：{binary}")

# 7. 最小可行候选：含找到、未找到和空列表三种情况
for cards, expected in [([8, 3, 5], 5), ([1, 2], None), ([], None)]:
    chosen = None
    for i, value in enumerate(cards):
        if value >= 4:
            if chosen is None or value < cards[chosen]:
                chosen = i
    picked = cards.pop(chosen) if chosen is not None else None
    assert picked == expected
print("候选筛选：通过")

# 8. 分组、半开区间删除和两层可达
items = [1, 2, 3, 4, 5, 6]
groups = [items[start::3] for start in range(3)]
assert groups == [[1, 4], [2, 5], [3, 6]]
del items[1:3]
assert items == [1, 4, 5, 6]
urls = [[2, 3], [3], []]
visited = set()
for page in urls[0]:
    visited.add(page)
    for next_page in urls[page - 1]:
        visited.add(next_page)
assert sorted(visited) == [2, 3]
print("分组 / 区间 / 两层可达：通过")

# 9. 双层退出与数位还原
found = False
pair = None
for i in range(3):
    for j in range(3):
        if i + j == 3:
            pair = (i, j)
            found = True
            break
    if found:
        break
assert pair == (1, 2)
number = 0
for digit in [2, 0, 2, 6]:
    number = number * 10 + digit
assert number == 2026
print("双层退出 / 数位还原：通过")

# 10. 五点均值模糊：只改内部，读旧矩阵、写新矩阵
source = [[1, 2, 3], [4, 100, 6], [7, 8, 9]]
blurred = [row[:] for row in source]
for i in range(1, len(source) - 1):
    for j in range(1, len(source[0]) - 1):
        total = (source[i][j] + source[i - 1][j] + source[i + 1][j]
                 + source[i][j - 1] + source[i][j + 1])
        blurred[i][j] = (total + 2) // 5
assert blurred == [[1, 2, 3], [4, 24, 6], [7, 8, 9]]
assert source[1][1] == 100
print("读旧写新：", blurred)
