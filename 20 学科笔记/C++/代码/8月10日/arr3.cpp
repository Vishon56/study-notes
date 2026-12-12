#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int arr[n] = {1};
    for (int j = 1; j <= n; j++) {
        arr[j+1] = arr[j] + 1;
    }
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}
