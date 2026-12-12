#include <iostream>
#include <vector>
#include <string>
#include <math.h>
using namespace std;

void draw(auto &martix,int x, int y, int h,int w) {
    if(h == 2) {
        martix[x+1][y] = '/';
        martix[x+2][y] = '\\';
        martix[x][y+1] = '/';
        martix[x+1][y+1] = '_';
        martix[x+2][y+1] = '_';
        martix[x+3][y+1] = '\\';
        return;
    } 
    int halfh = h / 2;
    int halfw = w / 2;
    draw(martix, x + halfw, y, h, w);
    draw(martix, x, y + h, h, w);
    draw(martix, x + halfw + 1, y + h, h, w);
    
}

int main() {
    int n;
    cin >> n;
    int w = 4 * n;
    int h = 2 * n;
    vector<string> martix (w, string(h, ' '));
        
        
    draw(martix, 0, 0, w, h);
    for(auto &x : martix) {
        for(auto &y : x) {
            cout << y;
        }
        cout << endl;
    }
    
    return 0;
}
