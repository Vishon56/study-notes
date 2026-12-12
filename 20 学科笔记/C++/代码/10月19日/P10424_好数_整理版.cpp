#include <iostream>
using namespace std;

// 按值传入：x 是候选数的副本，去掉数位不会改变 main 中的 i。
bool is_good(int x) {
    // i 从 1 开始表示个位；每轮检查后，位次加 1，并去掉当前个位。
    for (int i = 1; x != 0; i++, x /= 10) {
        if (x % 2 != i % 2) return false; // 一位不符合，整个整数就不符合。
    }
    return true; // 所有实际存在的数位都检查通过。
}

int main() {
    int num;
    cin >> num;
    int cnt = 0;
    for (int i = 1; i <= num; ++i) {
        cnt += is_good(i); // true 转成 1，false 转成 0。
    }
    cout << cnt << '\n';
    return 0;
}
