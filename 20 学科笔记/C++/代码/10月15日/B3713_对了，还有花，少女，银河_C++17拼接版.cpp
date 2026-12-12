#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<string> problems(m);
    // 引用当前元素，把题目名直接存入容器。
    for (auto& str : problems) {
        cin >> str;
    }

    while (n--) {
        string id;
        cin >> id;
        // 题目名只读；每位选手都从第一道题重新遍历。
        for (const auto& problem : problems) {
            string pattern;
            cin >> pattern;
            string correct = id + ".zip/" + id + "/"
                           + problem + "/" + problem + ".cpp";
            if (pattern == correct) {
                cout << "Fusu is happy!\n";
            } else {
                cout << "Fusu is angry!\n";
            }
        }
    }
    return 0;
}
