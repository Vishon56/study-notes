#include <iostream>
#include <string>
#include <vector>
#include <format>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> problems(m);
    for(auto& str : problems) cin >> str;
    //依次访问 problems
    // 中的每个字符串，给当前字符串起名叫 str，然后向它输入内容。

    while (n--) {
        string id;
        cin >> id;
        for (auto & problem : problems) {
            string pattern;
            cin >> pattern;
            if (pattern == format("{0}.zip/{0}/{1}/{1}.cpp", id, problem)) {
                cout << "fusu is happy" << endl;
            }
            else {
                cout << "fusu is engey" << endl;
            }
        }
    }
}
