# 整理版：整数输入、四则运算、明确处理错误路径。
# 原始 D:\Python\math.py 保持不变。

try:
    a = int(input("请输入第一个整数："))
    b = int(input("请输入第二个整数："))
except ValueError:
    print("ERROR：输入必须是整数")
else:
    operator = input("请输入运算符：").strip()
    result = None

    if operator == "+":
        result = a + b
    elif operator == "-":
        result = a - b
    elif operator == "*":
        result = a * b
    elif operator == "/":
        if b == 0:
            print("ERROR：除数不能为 0")
        else:
            result = a / b
    else:
        print("ERROR：不支持这个运算符")

    # 0 也是有效结果，因此不能只写 if result。
    if result is not None:
        print(f"Your answer is: {result}")
