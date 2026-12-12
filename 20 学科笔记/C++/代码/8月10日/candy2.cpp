#include <iostream>
#include <format>
using namespace std;

int main() {
    int arr[5];
    for (auto& x : arr) cin >> x;
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        int share = arr[i] / 3;
        sum += arr[i] % 3;
        arr[i] = share;
        arr[(i + 4) % 5] += share;
        arr[(i + 1) % 5] += share;
    }
    cout << format("{} {} {} {} {}", arr[0], arr[1], arr[2], arr[3], arr[4]) << endl;
    cout << sum << endl;
}
