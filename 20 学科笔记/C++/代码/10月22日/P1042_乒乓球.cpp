#include <iostream>
#include <string>
#include <cstdlib>  // 整数绝对值 abs
#include <vector>   
using namespace std;

void calculate(string &line, int num) {
    int win = 0, lose = 0;
    for (size_t i = 0; i < line.size(); i++) {
        if(line[i] == 'E') break;
        if ((line)[i] == 'W') win ++;
        if ((line)[i] == 'L') lose ++;

        if((win >= num || lose >= num)&&abs(win - lose) >= 2) {
            cout << win <<":"<< lose << endl;
            win = 0;
            lose = 0;
            continue;
        }
    }
    cout << win <<":"<< lose << endl;
}

int main() {
    string status, line;
    while (cin >> status) {
        line += status; // 字符串拼接技巧
        if (status.find('E') != string::npos) break;
    }
    calculate(line, 11);
    cout << '\n';
    calculate(line, 21);

    return 0;  
}