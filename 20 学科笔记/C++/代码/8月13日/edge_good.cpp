#include <iostream>
using namespace std;

// B2101 矩阵边缘元素之和：正确解法
int main() {
    int n, m;
    cin >> n >> m;
    int a[105][105] = {0};

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];

    int sum = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            // 单个 if 只执行一次函数体，角元素不会重复累加
            if (i == 0 || i == n-1 || j == 0 || j == m-1)
                sum += a[i][j];

    cout << sum << endl;
    return 0;
}
