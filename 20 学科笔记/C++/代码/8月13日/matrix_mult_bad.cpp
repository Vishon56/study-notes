#include <iostream>
using namespace std;

// B2105 初版：保留踩坑记录，切勿直接提交
int main() {
    *//初始化*                    // 坑1：*// 不是注释，会编译报错
    int n, m, k;
    cin >> n >> m >> k;
    int A[n][m];
    int B[m][k];
    int C[n][k]; *//二维矩阵*     // 坑1：同样注释写法错误
    for (auto& line : A) {
        for (auto& x : line) {
            cin >> x;
        }
    }
    for (auto& line : B) {
        for (auto& x : line) {
            cin >> x;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            for (int q = 0; q < m; q++) {
                // 坑2：C 没有清零，+= 会把乘积累加到垃圾值上
                C[i][j] += A[i][q] * B[q][j];
            }
        }
    }
    for (auto& line : C) {
        for (auto& x : line) {
            cout << x << ' ';
        }
        cout << endl;
    }
}
