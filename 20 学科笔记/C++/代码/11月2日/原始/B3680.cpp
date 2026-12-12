#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <algorithm>

using namespace std;

int main () {
    int n, m;
    cin >> n >> m;
    int sum = m + n;

    vector <pair<string, long long>> sur;
    vector <pair<string, long long>> hunt;
    while (sum --) {
        string name;
        char flag;
        long long exp;

        cin >> name >> flag >> exp;

        
        if(flag == 'S') {
            sur.push_back({name, exp});
        }

        else {
            hunt.push_back({name, exp});
        }
    }

    
    sort(sur.begin(), sur.end(), [](auto &a, auto &b){
            return a.second > b.second;
        });
        sort(hunt.begin(), hunt.end(), [](auto &a, auto &b){
            return a.second > b.second;
        });


        
        cout << get<0>(hunt[2]) << endl;
        
        for(int i = 5; i < 9; i++) {
            cout << get<0>(sur[i]) << endl;
        }
}