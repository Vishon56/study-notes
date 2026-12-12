#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

bool isInt(string &num) {
    //int
    size_t pos1 = num.find('.');
    size_t pos2 = num.find('/');
    size_t pos3 = num.find('%');
    return pos1 == string::npos && pos2 == string::npos
        && pos3 == string::npos;
}

bool isPer(string &num) {
    return num.find('%') != string::npos;
}

bool isFloat(string &num) {
    return num.find('.') != string::npos;
}

void rev(string &num) {
    size_t pos1 = num.find_first_of("./");
    size_t pos2 = num.find('%');

    // 整数：反转，再去前导零
    if (isInt(num)) {
        reverse(num.begin(), num.end());
        while (num.size() > 1 && num.front() == '0') {
            num.erase(0, 1);
        }
        cout << num << endl;
    }
    // 百分数：去掉符号，处理数字，再补回符号
    else if (isPer(num)) {
        num.erase(pos2);
        reverse(num.begin(), num.end());
        while (num.size() > 1 && num.front() == '0') {
            num.erase(0, 1);
        }
        num.push_back('%');
        cout << num << endl;
    }
    // 小数：两段分别反转，小数部分另去末尾零
    else if (isFloat(num)) {
        string sub1 = num.substr(0, pos1);
        string sub2 = num.substr(pos1 + 1);
        reverse(sub1.begin(), sub1.end());
        reverse(sub2.begin(), sub2.end());

        while (sub1.size() > 1 && sub1.front() == '0') {
            sub1.erase(0, 1);
        }
        // 保留用户写法；合法输入反转后通常无须去小数部分前导零
        while (sub2.size() > 1 && sub2.front() == '0') {
            sub2.erase(0, 1);
        }
        while (sub2.size() > 1 && sub2.back() == '0') {
            sub2.erase(sub2.size() - 1);
        }
        cout << sub1 << '.' << sub2 << endl;
    }
    // 分数：分子、分母各自按整数规则反转，不交换、不约分
    else {
        string sub1 = num.substr(0, pos1);
        string sub2 = num.substr(pos1 + 1);
        reverse(sub1.begin(), sub1.end());
        reverse(sub2.begin(), sub2.end());

        while (sub1.size() > 1 && sub1.front() == '0') {
            sub1.erase(0, 1);
        }
        while (sub2.size() > 1 && sub2.front() == '0') {
            sub2.erase(0, 1);
        }
        cout << sub1 << '/' << sub2 << endl;
    }
}

int main() {
    string num;
    cin >> num;
    rev(num);
    return 0;
}
