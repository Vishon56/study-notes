#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

// 奇数在前，同类升序；!= 0 也适用于负奇数。
bool comparer(int a, int b) {
    const bool aOdd = a % 2 != 0;
    const bool bOdd = b % 2 != 0;
    if (aOdd != bOdd) {
        return aOdd;
    }
    return a < b;
}

int main() {
    int arr[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
    sort(arr, arr + 9, comparer);
    cout << "named:";
    for (int value : arr) cout << ' ' << value;
    cout << '\n';

    // 重新使用原序列，演示同一规则的 lambda 写法。
    int arr2[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
    sort(arr2, arr2 + 9, [](int a, int b) {
        const bool aOdd = a % 2 != 0;
        const bool bOdd = b % 2 != 0;
        if (aOdd != bOdd) return aOdd;
        return a < b;
    });
    cout << "lambda:";
    for (int value : arr2) cout << ' ' << value;
    cout << '\n';

    vector<int> vec = {5, 8, 4, 3, 2, 100, 7, 1, 6};
    int target = 10;
    auto it = find_if(vec.begin(), vec.end(), [target](int value) {
        return value > target;
    });
    if (it != vec.end()) {
        cout << "found: " << *it << ", index: " << it - vec.begin() << '\n';
    } else {
        cout << "not found\n";
    }

    // 捕获发生在创建时；函数体在调用时执行。
    int x = 6;
    auto byValue = [x]() { return x; };
    auto byReference = [&x]() { return x; };
    x = 10;
    cout << "capture: " << byValue() << ' ' << byReference() << '\n';

    auto changeCopy = [x]() mutable { return ++x; };
    cout << "mutable: " << changeCopy() << ' ' << x << '\n';
    auto changeOriginal = [&x]() { x = 1; };
    changeOriginal();
    cout << "reference: " << x << '\n';

    // 默认捕获只针对需要捕获的外部局部变量。
    int y = 2, z = 3;
    auto allValue = [=]() { return x + y + z; };
    auto allReference = [&]() { x = y = z = 1; };
    allReference();
    cout << "defaults: " << allValue() << ' ' << x << ' ' << y << ' ' << z << '\n';

    x = 6;
    y = z = 0;
    auto mixed = [&, x]() {
        y = z = 1;
        return x;
    };
    x = 9;
    cout << "mixed: " << mixed() << ' ' << x << ' ' << y << ' ' << z << '\n';

    x = 6;
    auto initialized = [x, init = x * x]() { return x + init; };
    x = 9;
    cout << "init: " << initialized() << ' ' << x << '\n';
}
