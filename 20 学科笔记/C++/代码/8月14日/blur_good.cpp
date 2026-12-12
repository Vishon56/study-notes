#include <iostream>
using namespace std;

// B2108 图像模糊处理：正确解法
// 边缘不变；中间 = 自身 + 上下左右共 5 点灰度平均值（四舍五入）
int main() {
    int n, m;
    cin >> n >> m;
    int A[105][105] = {0};  // 原图（只读）
    int B[105][105] = {0};  // 结果（只写），避免就地修改污染邻居

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> A[i][j];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 || j == 0 || i == n-1 || j == m-1) {
                B[i][j] = A[i][j];  // 边缘像素不变
            } else {
                int sum = A[i][j] + A[i-1][j] + A[i+1][j] + A[i][j-1] + A[i][j+1];
                B[i][j] = (sum + 2) / 5;  // 四舍五入：先加一半除数 2，再整除
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cout << B[i][j] << ' ';
        cout << endl;
    }
    return 0;
}
