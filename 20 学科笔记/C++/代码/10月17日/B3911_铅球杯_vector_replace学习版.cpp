#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<string> str(n);
    vector<int> value(n);
    for (int i = 0; i < n; i++) {
        cin >> str[i] >> value[i];
    }

    // 只在读取全部句子之前清理一次上一行的换行。
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (k--) {
        string sentense;
        getline(cin, sentense);

        auto pos_left = sentense.find('{');
        while (pos_left != string::npos) {
            auto pos_right = sentense.find('}', pos_left + 1);
            string name = sentense.substr(
                pos_left + 1, pos_right - pos_left - 1
            );

            int value0 = 0;
            for (int i = 0; i < n; i++) {
                if (name == str[i]) {
                    value0 = value[i];
                    break;
                }
            }

            string replacement = to_string(value0);
            sentense.replace(
                pos_left, pos_right - pos_left + 1, replacement
            );
            // 字符串长度可能改变，从新插入的内容之后继续查找。
            pos_left = sentense.find(
                '{', pos_left + replacement.size()
            );
        }

        cout << sentense << endl;
    }
    return 0;
}
