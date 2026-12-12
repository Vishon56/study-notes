#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m, r;
    cin >> n >> m >> r;

    vector<int> f1(n), f2(n), p1(n), p2(n);

    for (auto& x : f1) cin >> x;
    for (auto& x : p1) cin >> x;
    for (auto& x : f2) cin >> x;
    for (auto& x : p2) cin >> x;

    for (int round = 0; round < n; round++) {
        int order;
        cin >> order;
        order--;  // 题目编号从 1 开始，vector 下标从 0 开始

        int index = -1;  // -1 表示尚未找到能接的牌

        // 找同花色、点数更大，并且点数最小的牌
        for (int i = 0; i < (int)f2.size(); i++) {
            if (f2[i] == f1[order] && p2[i] > p1[order]) {
                if (index == -1 || p2[i] < p2[index]) {
                    index = i;
                }
            }
        }

        if (index != -1) {  // 找到合法下标后才可删除
            f2.erase(f2.begin() + index);
            p2.erase(p2.begin() + index);
        }
    }

    cout << f2.size() << endl;
}
