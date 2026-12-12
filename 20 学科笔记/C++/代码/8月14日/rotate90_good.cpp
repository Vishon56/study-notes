#include <iostream>
using namespace std;

// B2107 图像旋转：顺时针 90 度
// A 是 n 行 m 列，旋转后 B 是 m 行 n 列
int main() {
    int n, m;
    cin >> n >> m;
    int A[105][105] = {0};  // 原图像
    int B[105][105] = {0};  // 旋转后的图像

    for (int i = 0; i < n; i++)       // 读入原图：n 行 m 列
        for (int j = 0; j < m; j++)
            cin >> A[i][j];

    for (int i = 0; i < m; i++)           // 结果有 m 行
        for (int j = 0; j < n; j++)       // 结果有 n 列
            B[i][j] = A[n - 1 - j][i];    // 顺时针 90 度：原列变新行，原行号反着取

    for (int i = 0; i < m; i++) {         // 输出 m 行
        for (int j = 0; j < n; j++)
            cout << B[i][j] << ' ';
        cout << endl;
    }
    return 0;
}
