#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> p(n);

    for (auto& x : p) {
        cin >> x;
    }

    do {
        int a = p.back();       // 保存最后一个元素
        p.pop_back();           // 删除最后一个元素
        p.insert(p.begin(), a); // 将原来的最后一个元素插入开头

        for (auto& x : p) {
            cout << x << ' ';
        }
        cout << endl;

    } while (p.back() != n);

    return 0;
}
