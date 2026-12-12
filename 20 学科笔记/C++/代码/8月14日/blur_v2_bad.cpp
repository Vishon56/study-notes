#include <iostream>
using namespace std;

// B2108 第二版：只差一行，但 0 分。保留踩坑记录，切勿直接提交
int main() {
    int n, m;
    cin >> n >> m;
    int A[n][m];
    int B[n][m];

    for (auto& line : A) {
        for (auto& x : line) {
            cin >> x;
        }
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            B[i][j] = A[i][j];  // 复制原图到 B（这一步已经对了）

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (!(i == 0 || j == 0 || j == m-1 || i == n-1)) {
                // 坑：+2/5 被解析成 + (2/5)，2/5=0，没除 5 也没四舍五入
                A[i][j] = (B[i][j] + B[i+1][j] + B[i-1][j] + B[i][j+1] + B[i][j-1]) + 2/5;
                // 正确：A[i][j] = (B[i][j] + ... + B[i][j-1] + 2) / 5;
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