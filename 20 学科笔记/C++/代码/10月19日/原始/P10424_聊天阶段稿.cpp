#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
using namespace std;

bool is_good(int x) {
    for(int i = 1; x!= 0;i++, x!= 10) {
        if(x % 2 != i % 2) return false;
    }
    return true;
}
int main() {
    int num;
    cin >> num;
    int cnt =0;
    for(int i = 1;i<=num;++ i) cnt += is_good(i);
    cout << cnt << endl;
    return 0;
}
