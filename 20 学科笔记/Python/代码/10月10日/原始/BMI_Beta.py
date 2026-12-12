#input
# user_age = input ("请输入你的年龄")
# print ("知道了,你今年" + user_age + "岁了")

#bmi = weight / (height xx 2 )
import math
user_weight = float(input("请输入你的体重"))
user_height = float(input("请输入你的身高"))

bmi = user_weight / (user_height ** 2)

print("你的BMI指数是" + str(bmi))

