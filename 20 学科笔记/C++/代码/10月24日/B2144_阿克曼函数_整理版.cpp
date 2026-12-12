#include <iostream>
using namespace std;

// 调用约定：m、n为非负整数；题目初始输入m<=3、n<=10。
// 递归产生的中间参数n可能超过10，不在函数内按输入上界拦截。
int ackermann(int m, int n) {
    if (m == 0) return n + 1;
    if (n == 0) return ackermann(m - 1, 1);  // 前一分支未返回，已知m>0。

    int inner = ackermann(m, n - 1);  // 先算内层，得到外层的第二个实参。
    return ackermann(m - 1, inner);   // 再计算外层，把最终结果返回调用处。
}

int main() {
    int m, n;
    cin >> m >> n;
    cout << ackermann(m, n) << '\n';
    return 0;
}
