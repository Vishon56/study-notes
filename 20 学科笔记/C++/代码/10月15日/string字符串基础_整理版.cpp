#include <iostream>
#include <limits>
#include <string>

using namespace std;

// 包含 starts_with / ends_with，请使用 C++20 编译。
int main() {
    // 1. 初始化：同原稿顺序，打印每种构造方式的结果。
    string str1 = "012345";
    string str2 = str1;
    string str3(6, '#');
    string str4(str1);
    string str5("012345");
    string str6(str1, 2);
    string str7(str1, 2, 2);
    string str8("012345", 2);
    string str9({48, '1', '2'});  // 本机 ASCII 兼容编码中，48 对应 '0'。
    string str10(str1.begin() + 1, str1.end() - 1);

    cout << "str1=" << str1 << '\n';
    cout << "str2=" << str2 << '\n';
    cout << "str3=" << str3 << '\n';
    cout << "str4=" << str4 << '\n';
    cout << "str5=" << str5 << '\n';
    cout << "str6=" << str6 << '\n';
    cout << "str7=" << str7 << '\n';
    cout << "str8=" << str8 << '\n';
    cout << "str9=" << str9 << '\n';
    cout << "str10=" << str10 << '\n';

    // 2. 输入输出：先独立读整行，再演示 >> 后转到下一行。
    // 输入三行：第一行是句子，第二行是一个词，第三行是另一句子。
    string line;
    if (!getline(cin, line)) return 0;
    cout << "line=[" << line << "]\n";

    string word;
    if (!(cin >> word)) return 0;
    cout << "word=[" << word << "]\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (!getline(cin, line)) return 0;
    cout << "next_line=[" << line << "]\n";

    // 范围遍历：读字符用副本；引用可修改原字符。
    string letters = "cat";
    cout << "traverse=";
    for (char c : letters) {
        cout << c << ' ';
    }
    cout << '\n';
    for (char& c : letters) {
        c = 'X';
    }
    cout << "changed=" << letters << '\n';
    cout << "size=" << letters.size() << '\n';
    cout << "index1=" << letters[1] << '\n';

    // 3. 常用函数：每个例子都明确当前字符串的状态。
    string str = "abc";
    str.insert(1, "def");
    cout << "insert=" << str << '\n';  // adefbc
    str = "abefbc";  // 和原稿一样，删除前主动重置内容。
    str.erase(1, 2);
    cout << "erase_count=" << str << '\n';  // afbc
    str.erase(1);
    cout << "erase_tail=" << str << '\n';  // a

    string a = "a";
    a.append("??bc");
    cout << "append=" << a << '\n';
    a.replace(1, 2, "xyz");
    cout << "replace=" << a << '\n';

    string b = "this is island";
    auto pos_first = b.find("is");
    auto pos_next = b.find("is", 3);
    auto pos_missing = b.find("that");
    cout << "find_first=" << pos_first << '\n';
    cout << "find_from3=" << pos_next << '\n';
    cout << boolalpha;
    cout << "not_found=" << (pos_missing == string::npos) << '\n';

    string f = "hello";
    string sub_f = f.substr(2, 3);
    string tail_f = f.substr(1);
    cout << "substr_count=" << sub_f << '\n';
    cout << "substr_tail=" << tail_f << '\n';
    cout << "source=" << f << '\n';
    cout << "starts=" << f.starts_with("hel") << '\n';
    cout << "ends=" << f.ends_with("llo") << '\n';

    string g = "123";
    int number = stoi(g);
    long long large_number = stoll(g);
    string number_text = to_string(number);
    cout << "stoi=" << number << '\n';
    cout << "stoll=" << large_number << '\n';
    cout << "to_string=" << number_text << '\n';
    return 0;
}
