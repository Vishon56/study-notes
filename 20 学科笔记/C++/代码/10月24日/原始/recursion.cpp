#include <iostream>
using namespace std;
//阶乘
int fact(int a) {
    if(a = 1) return 1;
    return fact(a-1) * a;
}


//斐波那契
vector <int> saved(n, -1); //记忆化搜索
int fib(int n) {
    if ( n<=2) return 1;
    if (saved[n] == -1) {
        saved[n] = fib(n-1) + fib(n - 2);
    }
    return saved[n];
}
int main() {
    cout << fact(3) << endl;
    return 0;
}

