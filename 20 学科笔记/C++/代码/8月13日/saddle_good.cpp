#include <iostream>
using namespace std;

// B2102 计算鞍点：正确解法
// 鞍点 = 所在行的最大值，同时是所在列的最小值
int main() {
    int arr[5][5];
    for (auto& line : arr)
        for (auto& x : line)
            cin >> x;

    bool found = false;                 // 标记：是否找到过鞍点
    for (int i = 0; i < 5; i++) {       // 遍历每一行
        for (int j = 0; j < 5; j++) {   // 遍历这一行的每一列
            bool isRowMax = true, isColMin = true;
            for (int k = 0; k < 5; k++) // 检查第 i 行：是否存在更大的元素
                if (arr[i][k] > arr[i][j]) { isRowMax = false; break; }
            for (int q = 0; q < 5; q++) // 检查第 j 列：是否存在更小的元素
                if (arr[q][j] < arr[i][j]) { isColMin = false; break; }
            if (isRowMax && isColMin) { // 同时满足，就是鞍点
                cout << i+1 << ' ' << j+1 << ' ' << arr[i][j] << endl;
                found = true;           // 找到后打上标记
            }
        }
    }
    if (!found) cout << "not found" << endl;  // 全部查完仍未找到才输出
    return 0;
}
