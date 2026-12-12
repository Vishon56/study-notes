#include <string>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

string change(int a, int n) { // a进制 n数字
    const string digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    vector<int> after_n;

    // 通用模板补充：本题乘积为正数，但转换 0 时也应得到 "0"。
    if (n == 0) return "0";

    while (n) {
        after_n.push_back(n % a);
        n /= a;
    }
    reverse(after_n.begin(), after_n.end());

    string result;
    for (int x : after_n) {
        result += digits[x];
    }
    return result;
}

int main() {
    int a;
    cin >> a;

    for (int i = 1; i <= a - 1; i++) {
        for (int j = 1; j <= i; j++) {
            if (j > 1) cout << ' ';
            cout << change(a, i) << '*' << change(a, j)
                 << '=' << change(a, i * j);
        }
        cout << '\n';
    }
    return 0;
}
