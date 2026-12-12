#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector <string> fomulates(n);
    vector <int> a,b,c;
    

    for(auto& s : fomulates) {
        cin >> s;

    }
    for(int i = 0;i<fomulates.size();i++) {

        int pos_x = fomulates[i].find("x");
        int pos_equal = fomulates[i].find("=");

        a.push_back(stoi(fomulates[i].substr(0, pos_x)));
        b.push_back(stoi(fomulates[i].substr(pos_x + 1,pos_equal-pos_x-1)));
        c.push_back(stoi(fomulates[i].substr(pos_equal +1)));

    }


    while (q--) {
        int cnt = 0;
        int l,r;
        cin >> l >> r;
        for(int x = l; x<=r;x++) {
            for(int i = 0; i<a.size();i++) {
                if(a[i] * x + b[i] == c[i]) {
                    cnt ++;
                    break;
                }
            }
        }
        cout << cnt << endl;
    }
    return 0;
}

























































