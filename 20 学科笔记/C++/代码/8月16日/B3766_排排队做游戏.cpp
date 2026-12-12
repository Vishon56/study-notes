#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, t;
    cin >> n >> t;

    vector<int> ids(n);
    for (auto &x : ids) {
        cin >> x;
    }

    vector<int> newids;

    while (t--) {
        int k;
        cin >> k;

        // i 遍历 k 个组；每个 i 是当前组的起始下标
        for (int i = 0; i < k; i++) {
            // j 沿当前组移动：i、i+k、i+2k……
            for (int j = i; j < n; j += k) {
                newids.push_back(ids[j]);
            }
        }

        // 新队伍成为下一条指令处理的当前队伍
        ids = newids;
        newids.clear();
    }

    for (auto &x : ids) {
        cout << x << ' ';
    }
    cout << '\n';
}
