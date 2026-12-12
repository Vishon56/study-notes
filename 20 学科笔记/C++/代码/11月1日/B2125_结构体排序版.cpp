#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int N;
    cin >> N;

    struct Student {
        int score;
        string name;
    };

    Student* stus = new Student[N];
    for (int i = 0; i < N; ++i) {
        cin >> stus[i].score >> stus[i].name;
    }

    // 按成绩升序排列，姓名与成绩作为完整记录一起移动。
    sort(stus, stus + N, [](const Student& a, const Student& b) {
        return a.score < b.score;
    });

    cout << stus[N - 1].name << '\n';
    delete[] stus; // 与 new Student[N] 配对。
    return 0;
}
