#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

using TIIB = tuple<int, int, bool>;

int main() {
    int n, k, t;
    cin >> n >> k >> t;

    vector<TIIB> pas(n); // 每条记录：x、y、是否为出生密码机，bool初始为false。
    for (auto& [x, y, hasSurvivor] : pas) {
        cin >> x >> y;
    }

    while (k--) {
        int xi, yi;
        cin >> xi >> yi;
        for (auto& [x, y, hasSurvivor] : pas) {
            if (x == xi && y == yi) {
                hasSurvivor = true; // 引用绑定，直接写回原记录。
                break;
            }
        }
    }

    int cnt = 0;
    while (t--) {
        int xi, yi;
        cin >> xi >> yi;

        int maxDis = -1; // 距离平方可能为0；确保第一台机器也能更新。
        bool withSurvivor = false;
        for (const auto& [x, y, hasSurvivor] : pas) {
            int dx = x - xi;
            int dy = y - yi;
            int dist = dx * dx + dy * dy;
            if (dist > maxDis) { // 相等时不换，保留编号较小的记录。
                maxDis = dist;
                withSurvivor = hasSurvivor;
            }
        }
        cnt += withSurvivor; // 本轮出生点满足条件则加1。
    }

    cout << cnt << '\n';
    return 0;
}
