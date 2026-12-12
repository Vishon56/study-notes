#include <iostream>
#include <vector>
using namespace std;

// 8月15日 vector 完整演示（中文注释）
// 编译：g++ vector_basic.cpp -std=c++17 -o vector_basic
int main() {
    // ---------- 声明 ----------
    vector<int> vi;          // 空的 int 向量，size() == 0
    vector<double> vd;       // 空的 double 向量
    vector<vector<int>> vvi; // 二维向量：外层元素是 vector<int>
    cout << vd.size() << ' ' << vvi.size() << endl; // 0 0

    // ---------- 下标访问 ----------
    vector<int> idx{10, 20, 30};
    cout << idx[0] << endl;    // 10，[] 不检查越界
    cout << idx.at(0) << endl; // 10，at 检查越界，越界会抛异常
    // idx.at(5);              // 运行时会报 out_of_range

    // ---------- 输入：push_back ----------
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        vi.push_back(x);       // 末尾追加，size 自动 +1
    }

    // ---------- 输出(1)：下标 ----------
    for (int i = 0; i < (int)vi.size(); i++)
        cout << vi[i] << ' ';
    cout << endl;

    // ---------- 输出(2)：范围 for ----------
    for (auto& x : vi)
        cout << x << ' ';
    cout << endl;

    // ---------- 初始化 ----------
    vector<int> v0(5);       // 5 个 0
    vector<int> v1(5, 1);    // 5 个 1
    vector<int> v2{1, 2, 3}; // 1,2,3
    vector<int> v3(v1);      // 复制 v1，也是 5 个 1
    cout << v0.size() << ' ' << v1.size() << ' ' << v2.size() << ' ' << v3.size() << endl; // 5 5 3 5

    vector<vector<int>> v4(2, vector<int>(8, 3)); // 2 行 8 列，全 3
    auto v5 = vector(2, vector(8, 3));            // C++17 自动推导类型
    cout << v4.size() << ' ' << v4[0].size() << endl; // 2 8
    cout << v5.size() << ' ' << v5[0][0] << endl;     // 2 3

    // ---------- 初始化后直接输入 ----------
    vector<int> v6(5);
    for (auto& x : v6)
        cin >> x;  // x 是引用，修改 x 就是修改容器元素

    // ---------- 赋值 ----------
    vector<int> k1{1, 2, 3};
    vector<int> k2;   // 空向量，size() == 0
    k1 = k2;          // 整体赋值：k1 也变成空向量
    cout << k1.size() << endl; // 0

    // ---------- 比较（字典序） ----------
    vector<int> k3{1, 2, 3};
    cout << (k1 < k3) << endl; // 1：空向量比任何非空向量小
    vector<int> a{1, 2, 5};
    vector<int> b{1, 2, 3};
    cout << (a < b) << endl;   // 0：第 2 个元素 5 > 3

    // ---------- 成员函数 ----------
    vector<int> v{1, 2, 3};
    cout << v.front() << endl; // 1
    cout << v.back() << endl;  // 3
    cout << v.size() << endl;  // 3
    cout << v.empty() << endl; // 0（非空）
    v.clear();                 // 清空
    cout << v.empty() << endl; // 1
    v.push_back(4);            // {4}
    v.pop_back();              // {}（清空后重新演示）
    v.resize(3);               // 变长补 0：{0,0,0}
    v.resize(5, 1);            // 再变长补 1：{0,0,0,1,1}

    // ---------- 迭代器遍历 ----------
    vector<int> itv{1, 2, 3, 4, 5, 6, 7, 8};
    for (auto iter = itv.begin(); iter != itv.end(); iter++)
        cout << *iter << ' ';  // *iter 是“解引用”，取出当前位置的元素
    cout << endl;
    // begin() 指向 1，begin()+4 指向 5，end() 指向 8 的后一个位置

    // ---------- erase ----------
    vector<int> e1{1, 2, 3, 4, 5};
    e1.erase(e1.begin());      // 删单个：{2,3,4,5}
    vector<int> e2{1, 2, 3, 4, 5};
    e2.erase(e2.begin() + 1, e2.begin() + 3); // 删 [1,3)：{1,4,5}

    // ---------- insert ----------
    vector<int> i1{1, 2, 3};
    i1.insert(i1.begin(), 4);              // {4,1,2,3}
    vector<int> i2{1, 2, 3};
    i2.insert(i2.begin(), {4, 5, 6});      // {4,5,6,1,2,3}
    vector<int> i3{1, 2, 3};
    vector<int> i4{4, 5, 6};
    i3.insert(i3.end(), i4.begin(), i4.end()); // {1,2,3,4,5,6}

    return 0;
}
