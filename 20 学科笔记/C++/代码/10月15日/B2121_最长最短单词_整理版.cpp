#include <iostream>
#include <cstring>

using namespace std;

int main() {
    char str[30000];
    cin.getline(str, 30000);

    char longlen[101], shortlen[101];
    char del[] = " ,.";

    char* token = strtok(str, del);
    if (token == nullptr) {
        return 0;
    }

    // 用第一个单词初始化两个答案，保证比较前都有有效字符串。
    strcpy(longlen, token);
    strcpy(shortlen, token);

    token = strtok(nullptr, del);
    while (token != nullptr) {
        auto len = strlen(token);

        // 严格比较：长度相同时，保留先出现的单词。
        if (len > strlen(longlen)) {
            strcpy(longlen, token);
        }
        if (len < strlen(shortlen)) {
            strcpy(shortlen, token);
        }

        token = strtok(nullptr, del);
    }

    cout << longlen << '\n';
    cout << shortlen << '\n';

    return 0;
}
