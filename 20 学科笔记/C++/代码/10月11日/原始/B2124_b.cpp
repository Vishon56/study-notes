#include <iostream>
#include <string.h>
#include <algorithm>
using namespace std;

int main() {
    char str[100];
    cin.getline(str,100);
    int len = strlen(str);
    bool no_reverse = false;
    for(int i =0,j = len - 1;i<j;i++,j--) {
        if(str[i] != str[j]) {
            no_reverse = true;
            break;
        }
    }
    cout << (no_reverse == 1 ? "no" : "yes") << endl;
}