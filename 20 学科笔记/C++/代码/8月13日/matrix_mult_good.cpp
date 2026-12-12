#include <iostream>
using namespace std;

// B2105 矩阵乘法：正确解法
// C[i][j] = A 第 i 行与 B 第 j 列的点积
int main() {
    int n, m, k;
    cin >> n >> m >> k;
    int A[105][105] = {0}, B[105][105] = {0}, C[105][105] = {0};

    for (int i = 0; i < n; i++)          // 读入 A：n 行 m 列
        for (int j = 0; j < m; j++)
            cin >> A[i][j];

    for (int i = 0; i < m; i++)          // 读入 B：m 行 k 列
        for (int j = 0; j < k; j++)
            cin >> B[i][j];

    for (int i = 0; i < n; i++)          // i 定位 C 的行
        for (int j = 0; j < k; j++)      // j 定位 C 的列
            for (int q = 0; q < m; q++)  // q 累加共享维度 m
                C[i][j] += A[i][q] * B[q][j];

    for (int i = 0; i < n; i++) {        // 输出：每行元素空格分隔，行末换行
        for (int j = 0; j < k; j++)
            cout << C[i][j] << ' ';
        cout << endl;
    }
    return 0;
}
