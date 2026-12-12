#include <iostream>
#include <string>
using namespace std;

int main() {
    string s1;
    getline(cin, s1);

    string correct;
    // 下标访问当前字符；筛选到新串，避免逐个删除的移动成本。
    for (size_t i = 0; i < s1.size(); ++i) {
        if ((s1[i] >= 'A' && s1[i] <= 'Z')
            || (s1[i] >= 'a' && s1[i] <= 'z')) {
            correct += s1[i];
        }
    }

    cout << correct << '\n';
    return 0;
}
