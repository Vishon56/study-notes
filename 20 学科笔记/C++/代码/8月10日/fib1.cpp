#include <iostream>
using namespace std;

int main() {
    int fib[29] = {1, 1};
    for (auto& x:fib) {
        for (int i = 2;i<=30;i++) {
            fib[i] = fib[i-1] + fib[i-2];
        }
    }
    for (int i = 0; i < 29; i++) cout << fib[i] << " ";
    cout << endl;
}
