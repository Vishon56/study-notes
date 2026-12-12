#include <iostream>
using namespace std;

// 用双层范围 for 和引用读入 n 行 m 列矩阵
int main() {
    int n, m;
    cin >> n >> m;
    int a[105][105] = {0};  // 固定大小，避免 VLA

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];
    return 0;
}
