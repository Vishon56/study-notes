#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

// 声明：先告诉编译器如何调用；默认参数只在这里写一次。
// 本例只计算非负整数次幂；调用者还需保证中间结果和结果在类型范围内。
long long power(int x, int y = 2);
double power(double x, int y = 2);
void swap(int& x, int& y);
void changeCopy(vector<int> vec);
void forwardVector(vector<int>& vec);
void forwardString(string& str);
void showVector(const vector<int>& vec);
void showString(const string& str);

int main() {
    cout << power(2, 3) << '\n';     // 8：整数底数、整数指数。
    cout << power(3) << '\n';        // 9：省略 y，使用默认值 2。
    cout << power(1.5, 2) << '\n';   // 2.25：选择 double 底数的重载。
    cout << power(2, 0) << '\n';     // 1：零次幂不进入循环。

    int a = 1, b = 2;
    swap(a, b);
    cout << a << "   " << b << '\n';

    vector<int> numbers = {1, 2};
    string text = "hello";
    changeCopy(numbers);             // 改的是副本，numbers 仍为 {1, 2}。
    showVector(numbers);
    forwardVector(numbers);          // 以下两种修改行为是本整理版新增的教学示例。
    forwardString(text);
    showVector(numbers);
    showString(text);
    return 0;
}

long long power(int x, int y) {
    if (y < 0) {
        throw invalid_argument("exponent must be nonnegative");
    }
    long long res = 1;
    for (int i = 0; i < y; ++i) {
        res *= x;
    }
    return res;
}

double power(double x, int y) {
    if (y < 0) {
        throw invalid_argument("exponent must be nonnegative");
    }
    double res = 1;
    for (int i = 0; i < y; ++i) {
        res *= x;
    }
    return res;
}

void swap(int& x, int& y) {
    int temp = x;
    x = y;
    y = temp;
}

void changeCopy(vector<int> vec) {
    vec.push_back(99);                // 只修改按值传入的副本。
}

void forwardVector(vector<int>& vec) {
    vec.push_back(99);                // 通过引用修改调用者的 vector。
}

void forwardString(string& str) {
    str += '!';                      // 通过引用修改调用者的 string。
}

void showVector(const vector<int>& vec) {
    for (int value : vec) {
        cout << value << ' ';
    }
    cout << '\n';
}

void showString(const string& str) {
    cout << str << '\n';             // 只读，不复制整个字符串。
}
