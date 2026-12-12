#include <iostream>
#include <algorithm>

// B2078: std::reverse basic demo
int main() {
    int arr[5] = {10, 20, 30, 40, 50};
    int n = 5;
    std::reverse(arr, arr + n);
    for (int i = 0; i < n; i++)
        std::cout << arr[i] << ' ';
    std::cout << std::endl;
    return 0;
}
