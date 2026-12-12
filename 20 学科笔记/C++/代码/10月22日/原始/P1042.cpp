#include <iostream>
#include <string>
#include <vector>   
using namespace std;

void calculate(string &status, int num) {
    int win = 0, lose = 0;
    for (int i = 0; i < status.size(); i++) {
        if(status[i] == 'E') break;
        if ((status)[i] == 'W') win ++;
        if ((status)[i] == 'L') lose ++;

        if(win + lose == num ||win - lose == 2|| lose - win == 2) {
            cout << win <<":"<< lose << endl;
            win = 0;
            lose = 0;
            continue;
        }
    }
}

int main() {
    string status;
    while (status.find("E") == -1) {
        getline(cin, status);
    }
    calculate(status, 11);
    cout << '\n';
    calculate(status, 21);

    return 0;  
}