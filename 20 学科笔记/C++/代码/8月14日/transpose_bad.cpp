#include <iostream>
using namespace std;

// B2106 初版：保留踩坑记录，切勿直接提交
int main() {
    int n, m;
    cin >> n >> m;
    int A[n][m];   // 坑1：VLA 变长数组，非标准写法
    int B[m][n];

    for (auto& line : A) {
        for (auto& x : line) {
            cin >> x;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {  // 坑2：B 是 m 行 n 列，内层应循环到 m，这里写成 n
            B[i][j] = A[j][i];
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
