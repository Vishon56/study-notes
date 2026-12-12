#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int sum = n + m;

    vector<pair<string, long long>> sur;
    vector<pair<string, long long>> hunt;

    while (sum--) {
        string name;
        char flag;
        long long exp;
        cin >> name >> flag >> exp;

        // 每条记录只追加到所属阵营。
        if (flag == 'S') {
            sur.push_back({name, exp});
        } else {
            hunt.push_back({name, exp});
        }
    }

    // 全部读入后，各按熟练度降序排序一次。
    auto cmp = [](const auto& a, const auto& b) {
        return a.second > b.second;
    };
    sort(sur.begin(), sur.end(), cmp);
    sort(hunt.begin(), hunt.end(), cmp);

    cout << get<0>(hunt[2]) << '\n'; // 跳过被禁用的前两名。
    for (int i = 5; i < 9; ++i) { // 跳过前五名，再选四名。
        cout << get<0>(sur[i]) << '\n';
    }

    return 0;
}
