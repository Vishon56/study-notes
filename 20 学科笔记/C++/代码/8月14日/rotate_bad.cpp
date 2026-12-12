#include <iostream>
using namespace std;

// B2107 初版：赋值方向写反，保留踩坑记录，切勿直接提交
int main() {
    int n, m;
    cin >> n >> m;
    int A[n][m];   // 坑1：VLA 变长数组，非标准写法
    int B[m][n];   // B 此时全未初始化

    for (auto& line : A) {
        for (auto& x : line) {
            cin >> x;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            A[i][j] = B[j][n - 1 - i];  // 坑2：方向写反，从空 B 读、写回 A，应为 B[j][n-1-i] = A[i][j]
        }
    }

    for (auto& line : B) {
        for (auto& x : line) {
            cout << x << ' ';
        }
        cout << endl;
    }
    return 0;
}
