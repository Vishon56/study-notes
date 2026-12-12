#include <iostream>
#include <string>
#include <vector>
#include <format>

using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<string> str(n);
    for(auto&s:str) {
        cin >> s;
    }


    while (q--) {
        int head;
        cin >> head;
        if(head == 1) {
            int x, y, i;
            cin >> x >> y >>i;
            str[y-1].insert(i,str[x-1]);
            continue;
        }
        if(head == 2) {
            int y;
            cin >> y;
            cout << str[y-1] << endl;
            continue;
        }
    }
    return 0;
}