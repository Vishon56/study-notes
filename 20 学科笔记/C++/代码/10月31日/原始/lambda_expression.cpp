#include <iostream>
#include <vector>

using namespace std;
 //先介绍sort函数（从小到大排序）
    //sort(开始，结束,自定义（函数）)
    //关于第三个“自定义”的介绍
    //必须是布尔型
//例如

bool comparer(int a, int b) {
    if (a % 2 != b % 2) {
        return a % 2 == 1;  // 奇偶不同：奇数在前
    }
    return a < b;          // 奇偶相同：升序
}

int main() {
    int arr[] = {5, 9, 4, 3, 2, 9, 7, 1, 6};
    sort(arr, arr + 9, comparer);

    // 1 3 5 7 9 2 4 6
    

    //关于匿名函数
    sort(arr, arr + 9, [](int a, int b) {
        if (a % 2 != b % 2) {
            return a % 2 == 1;  // 奇偶不同：奇数在前
        }
        return a < b;
    });

    //发散：STL类型的函数括号中的前两个值，一般都是起始和结束，第三个为一个函数，接受bool
    //下面实例可以阐述匿名函数的好处，可以将外界变量传入函数内部
    vector<int> vec = {5, 8, 4, 3, 2, 100, 7, 1, 6};
    int target = 10;
    find_if(vec.begin(), vec.end(), [target](int x) { //方括号 --> 捕获
        return x > target;
    });
    // find_if返回的是迭代器，需要减去起始迭代器或者数组的起始地址才能得到下标
    int index = find_if(vec.begin(), vec.end(), [target](int x) { //方括号 --> 捕获
        return x > target;
    }) - vec.begin();

    //捕获

    //1.值捕获,无法修改函数值

int x,y,z;
[x]() {
        x;
        //x = 1; // 错误
    };
    [&x]() {
        x;
        x = 1; //正确，引用捕获
    };


[=]() {
    x, y, z; //相当于值捕获x, y, z
};

[&]() {
    x = y = z = 1; //相当于值捕获x, y, z
};

//混合使用案例 

[&, x]() {
    x;
    y = z = 1; // 相当于值捕获x,引用捕获x, y
};

// 大部分情况下全局采用引用捕获即可

// 初始化捕获

int x = 6;
[x, init = x * x] () {
    x, init;
};
}

