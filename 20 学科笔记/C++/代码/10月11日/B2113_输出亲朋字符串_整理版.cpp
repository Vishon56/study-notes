#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char digits[101];
    char friends[101];

    cin >> digits;
    int len = static_cast<int>(strlen(digits));

    for (int i = 0; i < len; ++i) {
        friends[i] = digits[i] + digits[(i + 1) % len];
    }

    friends[len] = '\0';
    cout << friends << '\n';
    return 0;
}
