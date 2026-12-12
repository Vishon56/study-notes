#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char str[100];
    cin.getline(str, sizeof(str));

    int len = static_cast<int>(strlen(str));
    bool isPalindrome = true;

    for (int left = 0, right = len - 1; left < right; ++left, --right) {
        if (str[left] != str[right]) {
            isPalindrome = false;
            break;
        }
    }

    cout << (isPalindrome ? "yes" : "no") << '\n';
    return 0;
}
