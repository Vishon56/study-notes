#include <iostream>
using namespace std;

// B2102 初版：保留踩坑记录，切勿直接提交
int main() {
    int arr[5][5];
    for (auto& line : arr)
        for (auto& x : line)
            cin >> x;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; i < 5; j++) {  // 坑1：条件应是 j<5，写成 i<5 会死循环
            bool max, min = true;       // 坑2：只有 min 初始化了，max 是垃圾值
            for (int k = 0; k < 5; k++)
                if (arr[i][k] > arr[i][j]) { max = false; break; }
            for (int q = 0; q < 5; q++)
                if (arr[q][j] < arr[i][j]) { min = false; break; }
            if (max && min)
                cout << i+1 << ' ' << j+1 << endl;  // 坑3：漏输出了鞍点的值
        }
    }
    return 0;
}
