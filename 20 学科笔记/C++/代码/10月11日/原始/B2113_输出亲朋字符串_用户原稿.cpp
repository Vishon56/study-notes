#include <iostream>
#include <string.h>
#include <algorithm>
using namespace std;

int main() {
    char digits[101], str[101];
    cin >> digits;
    int len = strlen(digits);

    for (int i = 0; i < len; i++) {
        str[i] = digits[i] + digits[(i + 1) % len];
    }

    // str[len] = 0;
    cout << str << endl;

    return 0;
}
