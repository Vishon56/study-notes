#include <cstdlib>
#include <cstring>
#include <iostream>

int main() {
    // 预留足够容量；width 限制本次输入最多写入 99 个普通字符
    char input[100]{};
    std::cout << "请输入一个不含空格的字符串：";
    std::cin.width(sizeof(input));
    std::cin >> input;

    std::size_t len = std::strlen(input);
    std::cout << "字符串长度：" << len << '\n';

    char source[] = "ABC";

    // strcpy 会把 source 的终止字符 \0 一起复制过去
    char copied[20]{};
    std::strcpy(copied, source);
    std::cout << "复制结果：" << copied << '\n';

    // joined 必须为拼接后的全部字符和 \0 留出空间
    char joined[20] = "ab";
    std::strcat(joined, source);
    std::cout << "拼接结果：" << joined << '\n';

    int order = std::strcmp("apple", "banana");
    if (order < 0) {
        std::cout << "apple 的字典序更小\n";
    } else if (order == 0) {
        std::cout << "两个字符串相同\n";
    } else {
        std::cout << "apple 的字典序更大\n";
    }

    const char* found = std::strstr(joined, "ABC");
    if (found != nullptr) {
        std::cout << "ABC 第一次出现的下标：" << found - joined << '\n';
    }

    // strtok 会把分隔位置改写成 \0，因此必须使用可修改的字符数组
    char colors[] = "red,green,blue";
    for (char* token = std::strtok(colors, ",");
         token != nullptr;
         token = std::strtok(nullptr, ",")) {
        std::cout << "片段：" << token << '\n';
    }

    int numbers[3]{};
    std::memset(numbers, 0, sizeof(numbers));

    int sourceNumbers[3] = {10, 20, 30};
    int copiedNumbers[3]{};
    std::memcpy(copiedNumbers, sourceNumbers, sizeof(sourceNumbers));

    char integerText[] = "123";
    char longLongText[] = "1234567890123";
    char doubleText[] = "3.14";

    int integerValue = std::atoi(integerText);
    long long longLongValue = std::atoll(longLongText);
    double doubleValue = std::atof(doubleText);

    std::cout << integerValue << ' '
              << longLongValue << ' '
              << doubleValue << '\n';

    return 0;
}
