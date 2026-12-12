#include <iostream>
#include <string>
using namespace std;

int main() {
    string str, res;
    cin >> str;
    int len = str.size();
    int length = 1;
    char last = str[0];

    // 第一个字符已计数，从下标 1 开始检查。
    for (int i = 1; i < len; ++i) {
        if (str[i] == last) {
            ++length;
        } else {
            // 当前段结束：先输出旧段，再开始新段。
            res += to_string(length) + last;
            last = str[i];
            length = 1;
        }
    }

    // 最后一段不会再遇到不同字符，需要单独输出。
    res += to_string(length) + last;
    cout << res << '\n';
    return 0;
}
