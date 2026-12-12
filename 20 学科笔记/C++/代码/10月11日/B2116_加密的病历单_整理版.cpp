#include <algorithm>
#include <cctype>
#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char str[50];
    cin.getline(str, sizeof(str));

    int len = strlen(str);

    // 1. 反转大小写：解开最后一步加密
    for (int i = 0; i < len; ++i) {
        if (isupper(str[i])) {
            str[i] = tolower(str[i]);
        } else {
            str[i] = toupper(str[i]);
        }
    }

    // 2. 逆序：解开第二步加密
    reverse(str, str + len);

    // 3. 循环右移 3 位：解开第一步加密
    for (int i = 0; i < len; ++i) {
        if (isupper(str[i])) {
            str[i] = (str[i] - 'A' + 3) % 26 + 'A';
        } else {
            str[i] = (str[i] - 'a' + 3) % 26 + 'a';
        }
    }

    cout << str << '\n';
    return 0;
}
