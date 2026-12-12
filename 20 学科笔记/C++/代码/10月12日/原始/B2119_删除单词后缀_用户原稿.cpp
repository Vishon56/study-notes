#include <iostream>
#include <string.h>
using namespace std;

int main() {
    char str[33];
    cin.getline(str, 33);
    int len = strlen(str);

//     for(int i = len - 1;i >= 0;i--) {
//         if(str[i]=='r'&&str[i-1]=='e'&&len >= 3&&(i==len-1 || i==len-2)) {
//             str [i-1] = '\0';
//             break;
//         }
//         else if(str[i]=='y'&&str[i-1]=='l'&&len >= 3&&(i==len-1 || i==len-2)) {
//             str [i-1] = '\0';
//             break;
//         }
//         else if(str[i]=='g'&&str[i-1]=='n'&&str[i-2]=='i'&&len >= 4&&(i==len-1 || i==len-2) ||i==len - 3) {
//             str [i-2] = '\0';
//             break;
//         }
//     }

//     cout << str <<endl;
//     return 0;

// 废弃的错误写法
    if(str[len - 1] == 'r' &&str[len - 2] == 'e' && len >= 3) {
        str[len - 2] = '\0';
    }
    // if(len >= 3 && strcmp(str + len - 3 , "ing")) {
    //     str[len - 2] = '\0';
    // } // 更方便的一种写法
    else if(str[len - 1] == 'y' &&str[len - 2] == 'l' && len >= 3) {
        str[len - 2] = '\0';
    }
    else if(str[len - 1] == 'g' &&str[len - 2] == 'n' && str[len - 3] == 'i' && len >= 3) {
        str[len - 3] = '\0';
    }

    cout << str <<endl;
    return 0;
}
