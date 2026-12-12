#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char s1[31], s2[31];  // 最多 30 个字符，还要保存结尾 '\0'
    cin >> s1 >> s2;

    if (strstr(s2, s1) != nullptr) {
        cout << s1 << " is substring of " << s2 << endl;
    } else if (strstr(s1, s2) != nullptr) {
        cout << s2 << " is substring of " << s1 << endl;
    } else {
        cout << "No substring" << endl;
    }

    return 0;
}
