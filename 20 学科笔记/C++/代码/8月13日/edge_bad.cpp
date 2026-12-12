#include <iostream>
using namespace std;

// B2101 初版：三个 bug，保留作踩坑记录
int main() {
    int n, m;
    cin >> n >> m;
    int a[n][m]; *//二维矩阵*  // 坑1：*// 不是注释，会编译报错
    for (auto& line : a) {
        for (auto& x : line) {
            cin >> x;
        }
    }
    int sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // 坑2：arr 未声明，应该是 a
            // 坑3：最后一列应是 j == m-1，不是 j == n-1
            if (i == 0 || j == 0 || i == n-1 || j == n-1)
                sum += arr[i][j];
        }
    }
    cout << sum << endl;
}
