#include <iostream>
#include <string>
using namespace std;

int main() {
    string str;
    cin >> str;

    // find 返回起始下标或 string::npos，用 auto 保持类型一致。
    auto index = str.find("luogu");
    int cnt = 0;

    while (index != string::npos) {
        ++cnt;  // 统计当前已经找到的这一处。
        // 从当前起点后一位继续找，返回值仍是原串中的下标。
        index = str.find("luogu", index + 1);
    }

    cout << cnt << '\n';
    return 0;
}
