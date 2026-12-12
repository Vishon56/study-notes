#include <iostream>
#include <limits>
#include <map>
#include <string>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    map<string, int> values;
    for (int i = 0; i < n; i++) {
        string name;
        int value;
        cin >> name >> value;
        values[name] = value;
    }

    // 清除最后一行变量输入留下的换行，再开始按整行读取句子。
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (k--) {
        string sentense;
        getline(cin, sentense);

        string result;
        string::size_type pos = 0;
        while (pos < sentense.size()) {
            if (sentense[pos] == '{') {
                auto pos_right = sentense.find('}', pos + 1);
                string name = sentense.substr(pos + 1, pos_right - pos - 1);
                result += to_string(values[name]);
                pos = pos_right + 1;
            } else {
                result += sentense[pos];
                pos++;
            }
        }

        // 整句处理完后输出一次，包含没有占位符的句子。
        cout << result << endl;
    }
    return 0;
}
