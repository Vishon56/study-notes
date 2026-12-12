#include <iostream>
#include <cstring>  // memcpy
#include <cmath>    // std::round
using namespace std;

// B2108 图像模糊：优化版（memcpy 整块复制 + round 四舍五入）
int main() {
    int n, m;
    cin >> n >> m;
    int A[n][m];  // 结果（会被改写）
    int B[n][m];  // 原图副本（只读）

    for (auto& line : A) {
        for (auto& x : line) {
            cin >> x;
        }
    }

    // 整块复制：目标在前，源在后；sizeof(A) = n*m*4 字节
    memcpy(B, A, sizeof(A));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!(i == 0 || j == 0 || j == m-1 || i == n-1)) {
                int sum = B[i][j] + B[i+1][j] + B[i-1][j] + B[i][j+1] + B[i][j-1];
                A[i][j] = (int)round(sum / 5.0);  // 必须 5.0，整数除法会先截断
            }
        }
    }

    for (auto& line : A) {
        for (auto& x : line) {
            cout << x << ' ';
        }
        cout << endl;
    }
    return 0;
}