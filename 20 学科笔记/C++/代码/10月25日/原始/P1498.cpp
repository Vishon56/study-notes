#include <iostream>
#include <vector>
#include <string>
#include <math.h>
using namespace std;

void draw(auto& martix, int x, int y, int h, int w) {
    if (h == 2) {
        martix[x][y + 1] = '/';
        martix[x][y + 2] = '\\';

        martix[x + 1][y] = '/';
        martix[x + 1][y + 1] = '_';
        martix[x + 1][y + 2] = '_';
        martix[x + 1][y + 3] = '\\';
        return;
    }

    int halfh = h / 2;
    int halfw = w / 2;

    draw(martix, x,         y + w / 4, halfh, halfw); // 上方
    draw(martix, x + halfh, y,         halfh, halfw); // 左下
    draw(martix, x + halfh, y + halfw, halfh, halfw); // 右下
}

int main() {
    int n;
    cin >> n;
    int h = pow(2, n);
    int w = 2 * h;
    
    vector<string> martix (h, string(w, ' '));
        
        
    draw(martix, 0, 0, h, w);
    for(auto &x : martix) {
        for(auto &y : x) {
            cout << y;
        }
        cout << endl;
    }
    
    return 0;
}
