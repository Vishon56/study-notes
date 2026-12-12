#include <stdio.h>

int main(void) {
    double a, b, sum;
    char c;

    printf("please enter a b c in order:\n");
    scanf("%lf %lf %c", &a, &b, &c);

    if (c == '+') {
        sum = a + b;
    } else if (c == '-') {
        sum = a - b;
    } else if (c == '*') {
        sum = a * b;
    } else if (c == '/') {
        if (b == 0) {
            printf("ERROR! division by zero\n");
            return 0;
        }
        sum = a / b;
    } else {
        printf("ERROR! unknown operator\n");
        return 0;
    }

    // 四种合法运算都走到这里，统一输出结果
    printf("your answer: %f\n", sum);
    return 0;
}
