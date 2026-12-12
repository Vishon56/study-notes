#include <iostream>
using namespace std;

// B2092: Light switch error demonstration
// DO NOT submit - contains 3 bugs for learning
int main() {
    int n;
    cin >> n;
    bool light[n+1] = {};  // Bug 1: VLA not standard
    for (int i = 2; i <= n; i++) {  // Bug 2: start from i=1
        for (int j = i; j <= n; j += i) {
            light[j] = !light[i];    // Bug 3: !light[j]
        }
    }
    for (int i = 1; i <= n; i++) {
        if (!light[i]) cout << i << ' ';
    }
    cout << endl;
    return 0;
}
