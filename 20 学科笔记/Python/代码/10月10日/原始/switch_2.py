#python逻辑运算
#and or not
#and = && 与
#or = || 或
#not = ! 非


#判断闰年
run_year = False
feng_year = False
a = input("You need input a year:")
if int(a) % 4 ==0 and int(a) % 100 != 0:
    print("fengnian")
else:
    print("no")