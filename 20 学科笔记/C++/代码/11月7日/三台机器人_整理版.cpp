#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        long long A, B, C, K;
        cin >> A >> B >> C >> K;
        vector<long long> bots = {A, B, C};
        sort(bots.begin(), bots.end());

        long long leftGap = bots[1] - bots[0];
        long long rightGap = bots[2] - bots[1];

        // 移动较大间隔一侧的端点，最多移动到中间机器人处。
        long long shrink = min(K, max(leftGap, rightGap));
        cout << 2 * (leftGap + rightGap - shrink) << '\n';
    }

    return 0;
}
