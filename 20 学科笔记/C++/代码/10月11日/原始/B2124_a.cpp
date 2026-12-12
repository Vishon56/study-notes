#include <iostream>
#include <string.h>
#include <algorithm>
using namespace std;

int main() {
    char str1[100];
    char str2[100];
    cin.getline(str1, 100);
    strcpy(str2, str1);
    int is_reverse = 0;

    int len = strlen(str1);
    reverse(str1, str1 + len);

    for(int i = 0;i<strlen(str1);i++) {
        if (str1[i] = str2[i]) {
            is_reverse ++;
        }
    }
    if(is_reverse > 0) {
        cout << "yes" << endl;
    }
    else {
        cout << "no" << endl;
    }

    //strcmp(str1, str2) == 0    =0 相同
}