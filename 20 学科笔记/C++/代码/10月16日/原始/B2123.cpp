#include <iostream>
#include <string>

using namespace std;

int main() {
    string str, res;
    cin >> str;
    int len = str.size();
    int length = 1;
    char last = str[0];

    for(int i = 1;i<len; i++) {
        if(str[i] == last) {
            length ++;
            res += (to_string(length) + last);
            length = 1;  //回正
        }
        else {
            last = str[i];
        }
    }

    cout << res << endl;
    return 0;
}