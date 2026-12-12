#include <stdio.h>
#include <math.h>
//3.输入一个不多于5位的正整数，要求：（1）输出它是几位数，（2）分别输出每一位数字，（3）按逆序输出各位数字，如原数为321，则应输出123。
/* 应准备以下测试数据
要处理的数为1位正整数；
要处理的数为2位正整数；
要处理的数为3位正整数；
要处理的数为4位正整数；
要处理的数为5位正整数；
除此之外，程序还应当对不合法的输出作必要的处理。例如：
输入负数；
 */
using namespace std;
int main() {
    int num, digits = 0;
    scanf("%d",&num);
    if(num == 0) digits ++;
    if(num < 0) {
        printf("minus number is illegal\n");
        return 0;
    }

    for (int n = num; n != 0;) {
        n /= 10;
        digits ++; //位数
    }

    if(digits > 5) {
        printf("illegal number\n");
        return 0;
    }

    printf("digits is %d\n", digits);

    int arr[digits];
    int digits_temp = digits;
    for(int i = 0; i < digits_temp; i++) {;
        int temp = num / pow(10, digits-1);
        num = num - pow(10, digits-1) * temp;
        arr[i] = temp;
        printf("%d ", arr[i]);
        digits --;
    }
    printf("\n");
    for(int i = digits_temp - 1;i >= 0;i--) {
        printf("%d ", arr[i]);
    }
    return 0;
}