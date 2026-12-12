#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int N, R;
    cin >> N >> R;

    vector<int> a;

    while (N) {
        a.push_back(N % R); // 保存当前最低位
        N = N / R;
    }

    reverse(a.begin(), a.end());

    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i] < 10) {
            cout << a[i];
        } else {
            cout << char('A' + a[i] - 10);
        }
    }

    cout << endl;
    return 0;
}
