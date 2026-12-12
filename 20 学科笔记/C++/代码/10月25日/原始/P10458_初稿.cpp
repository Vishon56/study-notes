#include <iostream>
#include <vector>
#include <string>
#include <math.h>
using namespace std;

void draw(auto &martix,int x, int y, int size) {
    if(size == 1) {
        martix[x][y] = 'X';
    } 
    int offset = size / 3;
    int offsetplus = offset * 2;
    draw(martix, x, y, size/3);
    draw(martix, x + offsetplus, y, size/3);
    draw(martix, x + offset, y + offset, size/3);
    draw(martix, x, y + offsetplus, size/3);
    draw(martix, x + offsetplus, y + offsetplus, size/3);
}

int main() {
    int n;
    int m = pow(3, n-1);
    
    while (cin >> n) {
        vector<string> martix (3, string(3, ' '));
        if (n == -1 ) break;
        
        draw(martix, 0, 0, m);
        for(auto &x : martix) {
            for(auto &y : x) {
                cout << y;
            }
            cout << endl;
        }
        cout << '-' << endl;
    }
    return 0;
}