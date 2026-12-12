#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // int N;
    // cin >> N;

    // struct Student {
    //     int score;
    //     string name;
    // };
    // Student * stus = new Student[N];
    // for(int i = 0; i < N; i++) {
    //     cin >> stus[i].score >> stus[i].name;
    // }
    // sort(stus, stus + N, [](Student & a, Student & b) {
    //     return a.score < b.score;
    // });

    // cout << stus[N-1].name << endl;
    // return 0;

    int n;
    cin >> n;
    vector<pair<int, string>> vec(n);
    for(auto &[score, name] : vec) {
        cin >> score >> name;
    }
    cout << (*max_element(vec.begin(), vec.end())).second << endl;


}