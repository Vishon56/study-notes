#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main()
{
    int N;
    long long K;
    cin >> N >> K;

    vector<long long> a(N);
    for (long long &arrived : a) {
        cin >> arrived;
    }

    long long waiting = 0;
    long long maxQueue = 0;

    for (long long arrived : a) {
        waiting += arrived;
        maxQueue = std::max(maxQueue, waiting);
        waiting = std::max(0LL, waiting - K);
    }

    cout << maxQueue << ' ' << waiting << '\n';
    return 0;
}
