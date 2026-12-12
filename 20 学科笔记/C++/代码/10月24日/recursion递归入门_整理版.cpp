#include <iostream>
#include <vector>
using namespace std;

// 阶乘：调用约定为 0 <= n <= 20，结果用 long long 保存。
long long fact(int n) {
    if (n <= 1) return 1;  // 比较/判断，不是赋值；同时覆盖 0!。
    long long smaller = fact(n - 1);
    return n * smaller;  // 子调用返回以后，才完成当前层的乘法。
}

// 普通递归：只用小输入观察重复计算，例如 n <= 20。
long long fib_plain(int n) {
    if (n == 0) return 0;
    if (n <= 2) return 1;
    long long left = fib_plain(n - 1);
    long long right = fib_plain(n - 2);
    return left + right;
}

// 斐波那契记忆化：所有调用共用同一张表。
vector<long long> saved;

// 调用约定：0 <= n <= 92，且 saved 至少有 n + 1 个元素。
long long fib(int n) {
    if (n == 0) return 0;
    if (n <= 2) return 1;
    if (saved[n] != -1) return saved[n];  // 有答案就直接取。
    long long left = fib(n - 1);
    long long right = fib(n - 2);
    saved[n] = left + right;  // 两个子问题都有答案后再写入。
    return saved[n];
}

// 循环递推：同样约定 0 <= n <= 92。
long long fib_iter(int n) {
    if (n == 0) return 0;
    if (n <= 2) return 1;
    long long previous = 1, current = 1;
    for (int i = 3; i <= n; ++i) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}

// 观察递归调用前和调用后的执行时机，演示只传小的非负整数。
void walk(int n) {
    if (n == 0) return;
    cout << "enter " << n << '\n';
    walk(n - 1);
    cout << "leave " << n << '\n';
}

int main() {
    cout << "fact(3) = " << fact(3) << '\n';
    cout << "fact(0) = " << fact(0) << '\n';
    cout << "fib_plain(6) = " << fib_plain(6) << '\n';

    int n = 10;
    saved.assign(n + 1, -1);  // 下标为 0~n；只在整次计算前初始化。
    cout << "fib(10) = " << fib(n) << '\n';
    cout << "fib_iter(10) = " << fib_iter(n) << '\n';

    walk(3);
    return 0;
}
