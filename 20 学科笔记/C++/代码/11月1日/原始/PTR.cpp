#include <iostream>
#include <vector>
using namespace std;

int main() {

    //内存的表示
    int x;
    cout << & x << endl;
    cout << (unsigned long long) &x << endl; //对应的地址
    return 0;


    //指针的定义
    //指针存储的是“内存地址”（无符号整数），变量前加上 &  代表取地址

    // void* ptr;

    int i = 1;
    int * ptr = &i; //一般对应数据类型用对应的指针

    //PS : 不同类型的指针之间可以互相转换
    //void万能指针
    int i = 1;
    void * ptr = &i;

    double d = 1;
    void * ptr = &d;

    //指针的使用

    int var = 1;
    int* ptr = & var;
    cout << *ptr << endl; // 解引用
    // -> 1

    *ptr = 2;  // <---> var = 2 双向改变

    //PS:void指针无法解引用，因为没有定义其的类型

    //引用 和 指针一体两面
    //空指针
    int* p = NULL; //null = 0
    int* p = nullptr; //空指针
    

    //指针的特性
    //指针的加减会自动偏移（例如int占4个字节，所以+1 等于偏移4）

    int x = 1, y = 123;
    cout << &x << endl;
    cout << &y << endl;
    int * ptr = &x;
    cout << *(ptr + 1) << endl; // <-->
    cout << ptr[1] << endl; //等价于上一行代码，（语法糖）可以自动完成加减运算并且解引用
    //这个行为很危险，除非地址明确连续

    //下面是具有意义的实例，例如数组是明确连续的地址

    int arr[5] = {1, 2, 3, 4, 5};
    int *ptr = &(arr[0]);
    //int* ptr = arr; 数组在赋值给指针的时候进行了隐式转换
    for (int i = 0; i < 5; i++) {
        cout << ptr[i] << ' ';
    }cout << endl;

    //与vector相关的语法糖
    vector <int> vec;
    vector <int> * ptr = &vec;
    ptr -> push_back(2);
}