#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<string> str(n);
    for (auto& s : str) {
        cin >> s;
    }

    // 准备读取下一整行：丢弃本行剩余内容与换行。
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (q--) {
        string q_str;
        getline(cin, q_str);
        // 从已保存的整行字符串中，按空白拆出参数。
        istringstream input(q_str);
        string op;
        input >> op;

        if (op == "1") {
            string sx, sy, si;
            input >> sx >> sy >> si;
            int x = stoi(sx);
            int y = stoi(sy);
            int i = stoi(si);
            str[y - 1].insert(i, str[x - 1]);
        } else if (op == "2") {
            string sy;
            input >> sy;
            int y = stoi(sy);
            cout << str[y - 1] << '\n';
        }
    }
    return 0;
}
