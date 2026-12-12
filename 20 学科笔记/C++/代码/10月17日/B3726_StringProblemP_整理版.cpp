#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<string> str(n);
    for (auto& s : str) {
        cin >> s;
    }

    while (q--) {
        int head;
        cin >> head;
        if (head == 1) {
            int x, y, i;
            cin >> x >> y >> i;
            // 字符串编号减1；第i个字符后对应插入位置i。
            str[y - 1].insert(i, str[x - 1]);
            continue;
        }
        if (head == 2) {
            int y;
            cin >> y;
            cout << str[y - 1] << '\n';
            // 结束本次操作，继续处理剩余操作。
            continue;
        }
    }
    return 0;
}
