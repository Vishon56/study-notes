#include <iostream>
#include <string>
using namespace std;

int main() {
    string str;
    while (getline(cin, str)) {
        int cnt = 0;
        bool inWord = false;
        for (int i = 0;i < str.size(); i++) {
            bool isWord = false;
            if((str[i] >= 'Z'&& str[i] <= 'A') || (str[i] >= 'z'&& str[i] <= 'a')) {
                isWord = true;
            }

            if(isWord) {
                if(!inWord) {
                    cnt ++;
                    inWord = true;
                }
            }
            else {
                inWord = false;
            }
        }
        cout << cnt << endl;
    }
}
