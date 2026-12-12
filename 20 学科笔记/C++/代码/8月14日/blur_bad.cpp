#include <iostream>
using namespace std;

// B2108 初版：3 个 bug，保留踩坑记录，切勿直接提交
int main() {
    int n, m;
    cin >> n >> m;
    int A[n][m];   // 坑1：VLA 变长数组，非标准写法

    for (auto& line : A) {
        for (auto& x : line) {
            cin >> x;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!(i == 0 || j == 0)) {  // 坑2：漏了最后一行/列 i==n-1、j==m-1，会越界
                A[i][j] = (A[i+1][j] + A[i-1][j] + A[i][j+1] + A[i][j-1]) / 4;
                // 坑3：就地修改，后面的格子会读到新值；且漏算自身、直接截断未四舍五入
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
