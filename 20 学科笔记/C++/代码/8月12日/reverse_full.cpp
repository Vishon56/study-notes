#include <iostream>
#include <algorithm>

// B2078: std::reverse with splice demo
int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int n = sizeof(arr) / sizeof(arr[0]);
    std::cout << "Original: ";
    for (int i = 0; i < n; i++) std::cout << arr[i] << ' ';
    std::cout << "\n";
    std::reverse(arr, arr + n);
    std::cout << "Full reverse: ";
    for (int i = 0; i < n; i++) std::cout << arr[i] << ' ';
    std::cout << "\n";
    std::reverse(arr, arr + 4);
    std::cout << "First 4 reversed: ";
    for (int i = 0; i < n; i++) std::cout << arr[i] << ' ';
    std::cout << "\n";
    return 0;
}
