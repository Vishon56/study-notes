#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> table(n);
    for (auto& coin : table) {
        cin >> coin;
    }

    long long farmerSum = 0;
    long long bessieSum = 0;

    // 每次循环只完成一个玩家的一回合
    for (int turn = 0; !table.empty(); turn++) {
        long long currentSum =
            (turn % 2 == 0) ? farmerSum : bessieSum;

        int chosen = -1;  // -1 表示尚未找到符合条件的硬币

        // 在面额不超过钱包总额的硬币中，保留面额最大的下标
        for (int i = 0; i < static_cast<int>(table.size()); i++) {
            if (table[i] <= currentSum &&
                (chosen == -1 || table[i] > table[chosen])) {
                chosen = i;
            }
        }

        // 扫描完整张桌子仍未找到候选，才改为寻找最小硬币
        if (chosen == -1) {
            chosen = 0;

            for (int i = 1; i < static_cast<int>(table.size()); i++) {
                if (table[i] < table[chosen]) {
                    chosen = i;
                }
            }
        }

        if (turn % 2 == 0) {
            farmerSum += table[chosen];
        } else {
            bessieSum += table[chosen];
        }

        table.erase(table.begin() + chosen);
    }

    cout << farmerSum << ' ' << bessieSum << '\n';
    return 0;
}
