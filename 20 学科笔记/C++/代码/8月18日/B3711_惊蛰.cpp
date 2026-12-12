#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        long long n;
        cin >> n;

        // 不删除时已经是 4 的倍数
        if (n % 4 == 0) {
            cout << "Yes\n";
            continue;
        }

        vector<long long> num;

        // 取模拆位得到的是倒序数字
        while (n != 0) {
            num.push_back(n % 10);
            n /= 10;
        }
        reverse(num.begin(), num.end());

        bool found = false;
        int length = static_cast<int>(num.size());

        // 枚举所有非空连续删除区间 [i, j)
        for (int i = 0; i < length && !found; i++) {
            for (int j = i + 1; j <= length && !found; j++) {
                vector<long long> temp = num;
                temp.erase(temp.begin() + i, temp.begin() + j);

                // 题目不允许删光所有数字
                if (temp.empty()) {
                    continue;
                }

                // 把剩余数字重新拼成整数
                long long x = 0;
                for (long long d : temp) {
                    x = x * 10 + d;
                }

                if (x % 4 == 0) {
                    found = true;
                }
            }
        }

        cout << (found ? "Yes" : "No") << '\n';
    }

    return 0;
}
