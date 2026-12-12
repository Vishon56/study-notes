#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char str[10001];  // 最多 10000 个字符，再加结尾 '\0'
    cin.getline(str, sizeof(str));

    int len = strlen(str);
    for (int i = 0; i < len; ++i) {
        if ((str[i] >= 'b' && str[i] <= 'z') ||
            (str[i] >= 'B' && str[i] <= 'Z')) {
            --str[i];
        } else if (str[i] == 'a') {
            str[i] = 'z';
        } else if (str[i] == 'A') {
            str[i] = 'Z';
        }
    }

    cout << str << '\n';
    return 0;
}
