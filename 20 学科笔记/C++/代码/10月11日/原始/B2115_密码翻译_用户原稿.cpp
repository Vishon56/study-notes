#include <iostream>
#include <string.h>
using namespace std;

int main() {
    char str[10000];
    cin.getline(str, 10000);
    int len = strlen(str);
    for(int i = 0;i < len;i++) {
        if ((str[i] >= 'b' && str[i] <='z')||(str[i] >= 'B' && str[i] <='Z')) {
            str[i] = str[i]-1;
        }
        else if (str[i] == 'a') {
            str[i] = 'z';
        }
        else if (str[i] == 'A') {
            str[i] = 'Z';
        }
    }
    cout << str << endl;
}
