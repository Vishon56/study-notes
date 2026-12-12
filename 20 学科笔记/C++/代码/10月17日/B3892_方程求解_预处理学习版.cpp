#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<string> fomulates(n);
    vector<int> a, b, c;

    for (auto& s : fomulates) {
        cin >> s;
    }
    for (int i = 0; i < n; i++) {
        auto pos_x = fomulates[i].find('x');
        auto pos_equal = fomulates[i].find('=');

        a.push_back(stoi(fomulates[i].substr(0, pos_x)));
        b.push_back(stoi(fomulates[i].substr(
            pos_x + 1, pos_equal - pos_x - 1
        )));
        c.push_back(stoi(fomulates[i].substr(pos_equal + 1)));
    }

    // 所有询问都在1到1000之间，每个候选值只判断一次。
    bool hasSolution[1001] = {};
    for (int x = 1; x <= 1000; x++) {
        for (int i = 0; i < n; i++) {
            if (a[i] * x + b[i] == c[i]) {
                hasSolution[x] = true;
                break;
            }
        }
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        int cnt = 0;
        for (int x = l; x <= r; x++) {
            if (hasSolution[x]) {
                cnt++;
            }
        }
        cout << cnt << endl;
    }
    return 0;
}
