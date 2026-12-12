#include <iostream>
using namespace std;

// B2092: Light switch - correct solution
// Toggle: person i flips multiples of i, O(N log N)
int main() {
    int n;
    cin >> n;
    bool light[5005] = {};  // Fixed size
    for (int i = 1; i <= n; i++) {
        for (int j = i; j <= n; j += i) {
            light[j] = !light[j];
        }
    }
    for (int i = 1; i <= n; i++) {
        if (!light[i]) cout << i << ' ';
    }
    cout << endl;
    return 0;
}
