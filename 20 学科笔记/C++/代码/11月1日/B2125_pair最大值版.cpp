#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<pair<int, string>> vec(n);
    // 按引用绑定到当前 pair 的两个成员，输入写入原容器。
    for (auto& [score, name] : vec) {
        cin >> score >> name;
    }

    cout << (*max_element(vec.begin(), vec.end())).second << '\n';
    return 0;
}
