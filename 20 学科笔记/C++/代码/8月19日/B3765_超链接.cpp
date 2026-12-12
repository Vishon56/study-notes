#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;

    // urls[i] 保存第 i+1 号网页能够直接跳转到的网页编号
    vector<vector<int>> urls(n);

    for (vector<int>& url : urls) {
        int m;
        cin >> m;

        url.resize(m);
        for (int& target : url) {
            cin >> target;
        }
    }

    // 网页编号从 1 开始，因此开 n+1 个位置，直接用编号作下标
    vector<bool> visited(n + 1, false);
    visited[1] = true;  // 点击 0 次时位于 1 号网页

    // 第一次点击：只遍历 1 号网页上的链接
    for (int id : urls[0]) {
        visited[id] = true;

        // 第二次点击：遍历第一次到达的 id 号网页上的链接
        for (int id2 : urls[id - 1]) {
            visited[id2] = true;
        }
    }

    int count = 0;
    for (bool isVisited : visited) {
        count += isVisited;
    }

    cout << count << '\n';
    return 0;
}
