#include <iostream>
#include <string>
using namespace std;

int main() {
    string str, res;
    cin >> str;
    int len = str.size();
    int length = 1;
    char last = str[0];

    // str[len] 可以读取，值为 '\0'，不是越界读取。
    // 输入只含数字，末尾 '\0' 与 last 不同，会进入 else 保存最后一段。
    for (int i = 1; i <= len; ++i) {
        if (str[i] == last) {
            ++length;
        } else {
            // 必须先用旧状态编码，再更新当前段。
            res += to_string(length) + last;
            last = str[i];
            length = 1;
        }
    }

    // 最后一段已在 i == len 时保存，不再重复追加。
    cout << res << '\n';
    return 0;
}
