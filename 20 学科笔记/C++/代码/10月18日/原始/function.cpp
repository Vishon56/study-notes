#include <iostream>
#include <vector>
#include <string>

using namespace std;
long long power(int x, int y) { //形式参数parameter
    if ( x == 1) return 1; //return的作用：返回+直接结束函数
    long long res = 1; //可以给形参赋一个默认值，若无调用则按默认值输入
    while(y--) {
        res *= x;
    }
    return res;//return不一定放在最后返回
}
double power(double x, double y) { //函数重载
    double res = 1; //c++会根据参数信息智能判断
    while(y--) {
        res *= x;
    }
    return res;
}

//void(空函数)不需要return

//一个很常用的函数swap(将两个函数值进行交换)
void swap(int &x, int &y) {  // &的作用是让x,y代表下面的变量
    int temp = x;
    x = y;
    y = temp;
}
int main() {
    power(2, 3);  //实际参数argument

    int a = 1, b = 2;
    swap(a, b);
    cout << a << "   " << b << endl;
    return 0;


//!!!性能方面：对于非基础类型（string vector），若不加&则相当于
//新建立一个空组，再将实参赋值给形参，性能低效，非必要使用&使其指向同一个内存

//例如
void forwardVector(vector<int> &vec);
void forwardString(string &str);

} 