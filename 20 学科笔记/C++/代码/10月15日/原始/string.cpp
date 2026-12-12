#include <iostream>
#include <string>

using namespace std;

int main() {
    // c++ 风格的字符串string
    // 1.初始化
    string str1 = "012345";
    string str2 = str1;

    //以下是构造函数的方法
    string str3(6, '#');
    string str4(str1);
    string str5("012345");
    string str6(str1, 2);
    string str7(str1, 2, 2); //创建一个新字符串 str7，从 str1 的下标 2 开始，复制 2 个字符。
    string str8("012345", 2);
    string str9({48, '1', '2'}); // 48转换成ascii码
    string str10(str1.begin() + 1, str1.end() - 1); //迭代器

    // 2.输入/输出
    string str;
    cin >> str;
    cout << str;
    getline(cin, str);
    for (char&c :str) {
    } //遍历

    // 3.相关的函数
    str = "abc";
    str.insert(1, "def");
    // -> "abefbc" inset可以不用迭
    str = "abefbc";
    str.erase(1, 2);
    // -> "afbc"

    str.erase(1);
    // -> "a"

    string a = "a";
    a.append("??bc");
    // -> "a??bc"
    a.replace(1, 2, "xyz");
    // -> "axyzbc"

    string b = "this is island";
    int pos = b.find("is");
    // -> 2 

    string c = "this is island";
    int pos = c.find("is", 3);
    // -> 5 

    string d = "this is island";
    int pos = d.find("that");
    // string::npos(unsigned long long)

    //if (str.find("xyz") == -1) {} <-> if (str.find("xyz") == string::npos) {} 

    string f = "hello";
    string sub_f = sub_f.substr(2, 3);
    // -> "llo"

    string sub_f = sub_f.substr(1);
    // -> "ello"

    bool res = sub_f.starts_with("hel");
    // -> true
    bool res_ = str.ends_with("llo");
    // -> true

    string g = "123";
    int i = stoi(g); // i对应int
    // -> 123 将字符串转化成数字
    long long ll = stoll(g);

    int i = 123;
    string i = to_string(i);
    // -> 123
}   