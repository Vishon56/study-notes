#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string str;
    cin >> str;

    int len = str.size();
    
    int index =0,length = 1;
    int cnt = 0;

    while (index < len) {
        string sub = str.substr(index, length);
        string rev_sub = sub;

        reverse(rev_sub.begin(), rev_sub.end());
            if (rev_sub == sub) {
                cnt ++;
            }
        index += length;
        length ++;

        

    }
    cout << cnt << endl;
    return 0;
}