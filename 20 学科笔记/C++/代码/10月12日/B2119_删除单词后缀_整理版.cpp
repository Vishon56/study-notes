#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char str[33];  // 最多 32 个字符，再加结尾 '\0'
    cin.getline(str, sizeof(str));

    int len = strlen(str);

    if (len >= 2 && strcmp(str + len - 2, "er") == 0) {
        str[len - 2] = '\0';
    } else if (len >= 2 && strcmp(str + len - 2, "ly") == 0) {
        str[len - 2] = '\0';
    } else if (len >= 3 && strcmp(str + len - 3, "ing") == 0) {
        str[len - 3] = '\0';
    }

    cout << str << endl;
    return 0;
}
