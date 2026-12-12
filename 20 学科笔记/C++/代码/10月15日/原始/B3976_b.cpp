#include <iostream>
#include <string>
using namespace std;

int main() {
    string s1;
    int len = s1.size();
    for (int i = 0;i<len;i++) {
        if (!(s1[i] >= 'A' && s1[i] <= 'Z')||!(s1[i] >= 'a' && s1[i] <= 'z')) {
            s1.erase(i,1);
        }
    }

    cout << s1 << endl;
    return 0;
}