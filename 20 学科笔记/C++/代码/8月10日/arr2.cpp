#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    int arr[105] = {0};
    arr[0] = 1;
    for (int j = 1; j < n; j++) {
        arr[j] = arr[j-1] + 1;
    }
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}
