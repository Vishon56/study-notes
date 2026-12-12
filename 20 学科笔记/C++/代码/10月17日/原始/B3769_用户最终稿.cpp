#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int q;
    cin >> q;
    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;

        int amount1 = r1 - l1 + 1;
        int amount2 = r2 - l2 + 1;
        // 从左端点对应的下标开始截取，保留原字符串供下一次询问使用。
        string sub1 = s.substr(l1 - 1, amount1);
        string sub2 = t.substr(l2 - 1, amount2);

        if (sub1 == sub2) {
            cout << "ovo" << endl;
        } else if (sub1 > sub2) {
            cout << "erfusuer" << endl;
        } else {
            cout << "yifusuyi" << endl;
        }
    }
    return 0;
}