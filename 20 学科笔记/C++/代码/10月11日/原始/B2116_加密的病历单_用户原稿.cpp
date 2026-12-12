#include <iostream>
#include <string.h>
#include <algorithm>
#include <ctype.h>

using namespace std;

int main() {
    char str[50];
    cin.getline(str, 50);
    int len = strlen(str);

    for (int i = 0; i < len; i++) {
        /* if ('A' <= str[i] && str[i] <= 'Z') {
            str[i] = str[i] + 32;
        }
        else if ('a' <= str[i] && str[i] <= 'z') {
            str[i] = str[i] - 32;
        } */ // 方法1

        if (isupper(str[i])) {
            // 方法2
            str[i] = tolower(str[i]);
        } else {
            str[i] = toupper(str[i]);
        }
    }

    reverse(str, str + len);

    for (int i = 0; i < len; i++) {
        str[i] = str[i] + 3;
    }

    cout << str << endl;
}
