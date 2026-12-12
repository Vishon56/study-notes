#include <iostream>
#include <math.h>
#include <vector>
using namespace std;


void mercy(auto &square, int x, int y,int size) {
    if (size == 1) return;
    int half = size / 2;
    //对左上角的人进行mercy
    for (int i = x;i < x+half; i++) {
        for (int j = y; j < y + half; j++) {
            square[i][j] = 0;
        }
    }
    mercy (square, x+half,y,half);
    mercy (square, x, y+half,half);
    mercy (square, x + half,y + half,half);
}
int main() {
    int n;
    cin >> n;
    auto square = vector (pow(2, n), vector (pow(2, n), 1));
    mercy(square, 0, 0, pow(2, n));
    for(auto x : square) {
        for (auto y : x) {
            cout << y << ' ';
        }cout << endl;
    }

    return 0;
}