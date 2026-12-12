#include <iostream>
using namespace std;

// B2106 矩阵转置：正确解法
// A 是 n 行 m 列，转置结果 B 是 m 行 n 列
int main() {
    int n, m;
    cin >> n >> m;
    int A[105][105] = {0};  // 固定大小，避免 VLA
    int B[105][105] = {0};  // 结果矩阵，m 行 n 列

    for (int i = 0; i < n; i++)       // 读入 A：n 行 m 列
        for (int j = 0; j < m; j++)
            cin >> A[i][j];

    for (int i = 0; i < m; i++)       // B 有 m 行，外层循环到 m
        for (int j = 0; j < n; j++)   // B 有 n 列，内层循环到 n
            B[i][j] = A[j][i];        // 行列互换：B[i][j] = A[j][i]

    for (int i = 0; i < m; i++) {     // 输出 m 行
        for (int j = 0; j < n; j++)   // 每行 n 个元素
            cout << B[i][j] << ' ';
        cout << endl;
    }
    return 0;
}
