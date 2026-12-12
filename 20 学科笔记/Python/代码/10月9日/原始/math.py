#+ - * /
#乘方 2 ** 3 ==> 2^3

# import math #导入数学函数
# math.sin(1)
# #codex帮我补齐python官方文档库里的math函数
# math.log2(8)

# #四则运算计算器

a = int(input("请输入第一位数字:"))
b = int(input("请输入第二位数字:"))
c = input("请输入运算符")
if c == '+':
    sum = a + b
if c == '-':
    sum = a - b
if c == '*':
    sum = a * b
if c == '/':
    if b == 0:
        print("ERROR")
    else:
        sum = a / b


print("Your answer is:" + str(sum))