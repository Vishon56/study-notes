#include <cctype>
#include <cstring>
#include <iostream>
using namespace std;

int main() {
    int cnt = 0;
    char str[256];  // 最多 255 个输入字符，加上结尾 \0

    cin.getline(str, sizeof(str));

    for (size_t i = 0, len = strlen(str); i < len; ++i) {
        if (isdigit(static_cast<unsigned char>(str[i]))) {
            ++cnt;
        }
    }

    cout << cnt << '\n';
    return 0;
}
