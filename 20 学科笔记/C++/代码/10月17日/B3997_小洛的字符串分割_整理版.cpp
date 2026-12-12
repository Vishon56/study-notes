#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string str;
    cin >> str;

    int len = str.size();
    int index = 0, length = 1;
    int cnt = 0;

    // 只有存在正文字符时才取一段，避免把空串计入答案。
    while (index < len) {
        string sub = str.substr(index, length);
        string rev_sub = sub;
        reverse(rev_sub.begin(), rev_sub.end());

        if (rev_sub == sub) {
            ++cnt;
        }

        // 先按当前段长度移动，再增加下一段的目标长度。
        index += length;
        ++length;
    }

    cout << cnt << '\n';
    return 0;
}
