#include <iostream>
#include <vector>
using namespace std;

int main() {
    // 1. 取地址：地址的具体显示值由本次运行决定。
    int x = 0;
    cout << "address of x: " << &x << '\n';

    // 2. 指针保存地址，解引用访问原变量。
    int var = 1;
    int* ptr = &var;
    cout << "initial: " << *ptr << '\n';
    cout << boolalpha << "same target: " << (ptr == &var) << '\n';
    cout << "pointer itself: " << &ptr << '\n';
    *ptr = 2;
    cout << "after *ptr = 2: " << var << '\n';
    var = 3;
    cout << "after var = 3: " << *ptr << '\n';

    // 3. 引用是别名；给引用赋值会修改原变量。
    int& ref = var;
    ref = 4;
    cout << "reference: " << var << ' ' << *ptr << '\n';

    // 4. void* 保存对象地址；恢复正确类型后才读取。
    void* raw = &var;
    int* restored = static_cast<int*>(raw);
    cout << "void* round trip: " << *restored << '\n';
    double d = 1.5;
    raw = &d;
    double* restoredDouble = static_cast<double*>(raw);
    cout << "double round trip: " << *restoredDouble << '\n';

    // 5. 空指针先判断，再决定是否访问。
    int* empty = nullptr;
    if (empty == nullptr) {
        cout << "empty: nullptr\n";
    }

    // 6. 数组保证元素连续；下标从0开始。
    int arr[5] = {1, 2, 3, 4, 5};
    int* arrPtr = arr; // 此处转换为首元素指针，等价于 &arr[0]。
    cout << "array:";
    for (int i = 0; i < 5; ++i) {
        cout << ' ' << arrPtr[i];
    }
    cout << '\n';
    cout << "equivalent: " << *(arrPtr + 1) << ' ' << arrPtr[1] << '\n';
    cout << "int bytes: " << sizeof(int) << '\n';
    int* end = arr + 5; // 可以形成尾后指针，不能读取 *end。
    cout << "element count: " << end - arrPtr << '\n';

    // 7. -> 通过对象指针调用成员，等价于 (*vecPtr).push_back(2)。
    vector<int> vec;
    vector<int>* vecPtr = &vec;
    vecPtr->push_back(2);
    int* elemPtr = vec.data(); // 当前非空，此时可以读取首元素。
    cout << "vector: " << vec[0] << ' ' << *elemPtr << '\n';
    return 0;
}
