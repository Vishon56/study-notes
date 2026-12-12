#include <iostream>
#include <string>
using namespace std;

int main() {
    string s1;
    getline(cin, s1);

    string correct;
    // 只读取字符，用字符副本即可；不删除正在遍历的字符串。
    for (char pos : s1) {
        if ((pos >= 'A' && pos <= 'Z') || (pos >= 'a' && pos <= 'z')) {
            correct += pos;
        }
    }

    cout << correct << '\n';
    return 0;
}
