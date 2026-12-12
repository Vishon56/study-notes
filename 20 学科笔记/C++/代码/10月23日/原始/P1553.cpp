#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

bool isInt(string &num) {
    //int
    int pos1 = num.find('.');
    int pos2 = num.find('/');
    int pos3 = num.find('%');
    if(pos1 == -1 && pos2 == -1 && pos3 == -1) return true;
    else return false;
}
bool isPer(string &num) {
    int pos_p = num.find('%');
    if(pos_p != -1) return true;
    else return false;
}

bool isFloat(string &num) {
    int pos_dot = num.find('.');
    if(pos_dot != -1) return true;
    else return false;
}
void rev(string &num) {
    size_t pos1 = num.find_first_of("./");
    int pos2 = num.find('%');

    if (isInt(num)) {
    reverse(num.begin(), num.end());

    while (num.size() > 1 && num.front() == '0') {
        num.erase(0, 1);
    }

    cout << num << endl;
    }

    else if(isPer(num)) {
        num.erase(pos2);
        reverse(num.begin(), num.end());
        int pos0 = num.find('0');
        while (num.size() > 1 && num.front() == '0') {
        num.erase(0, 1);
        }
        num.push_back('%');
        cout << num << endl;
    }
    else if(isFloat(num)) {
        string sub1 = num.substr(0,pos1);
        reverse(sub1.begin(), sub1.end());
        string sub2 = num.substr(pos1+1);
        reverse(sub2.begin(), sub2.end());

        int pos0_1 = sub1.find('0');
        while (sub1.size() > 1 && sub1.front() == '0') {
        sub1.erase(0, 1);
        }

        int pos0_2 = sub2.find('0');
        while (sub2.size() > 1 && sub2.front() == '0') {
        sub2.erase(0, 1);
        }
        while (sub2.size() > 1 && sub2.back() == '0') {
        sub2.erase(sub2.size() - 1);
        }
        cout << sub1 << '.' << sub2 << endl;
        
        

    }
    else {
        string sub1 = num.substr(0,pos1);
        reverse(sub1.begin(), sub1.end());
        string sub2 = num.substr(pos1+1);
        reverse(sub2.begin(), sub2.end());

        int pos0_1 = sub1.find('0');
        while (sub1.size() > 1 && sub1.front() == '0') {
        sub1.erase(0, 1);
        }

        int pos0_2 = sub2.find('0');
        while (sub2.size() > 1 && sub2.front() == '0') {
        sub2.erase(0, 1);
        }
        cout << sub1 << '/' << sub2 << endl;
        
        
    }
    return;
}

int main() {
    string num;
    cin >> num;
    rev(num);
    return 0;

}