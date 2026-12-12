#include <iostream>
#include <string.h>
#include <ctype.h>  // 使用函数 isdigit
using namespace std;

int main() {
    int cnt = 0;
    char str[256];  // 255 + 1 存下终止符

    // 因为题目输入要求有空格，所以用 getline
    cin.getline(str, 256);

    for (int i = 0; i < strlen(str); i++) {
        // cnt += isdigit(str[i]);  // 写法 1

        if (str[i] >= '0' && str[i] <= '9') {
            cnt++;
        }  // 写法 2

        // if (isdigit(str[i])) cnt++;
    }

    cout << cnt << endl;
    return 0;
}
