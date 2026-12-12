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

        cnt += get<2>(*max_element(
            pas.begin(), pas.end(),
            [&](const TIIB& a, const TIIB& b) {
                const auto& [ax, ay, hasA] = a;
                const auto& [bx, by, hasB] = b;
                int dax = ax - xi;
                int day = ay - yi;
                int dbx = bx - xi;
                int dby = by - yi;
                int dista = dax * dax + day * day;
                int distb = dbx * dbx + dby * dby;
                return dista < distb; // 定义a的距离是否小于b。
            })); // 首个最大记录 -> 完整tuple -> 第三个bool字段。
    }

    cout << cnt << '\n';
    return 0;
}
