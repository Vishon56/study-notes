#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string s,t;
    cin >> s >> t;
    int q;
    cin >> q;
    //vector <string> S,T;
    while(q --) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;

        int amount1 = r1 - l1 + 1;
        int amount2 = r2 - l2 + 1;
        s = s.substr(r1 - 1 , amount1);
        t = t.substr(r2 - 1 , amount2);

        if (s == t) {
            cout << "ovo" << endl;
        }
        if (s > t) {
            cout << "erfusuer" << endl;
        }

        if (s < t) {
            cout << "yifusuyi" << endl;
        }
    }
    return 0;
}