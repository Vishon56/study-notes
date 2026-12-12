#include <iostream>
#include <vector>
#include <string>
using namespace std;

void draw(auto& martix, int x, int y, int size) {
    if (size == 1) {
        martix[x][y] = 'X';
        return;
    }
    int offset = size / 3;
    int offsetplus = offset * 2;
    draw(martix, x, y, offset);
    draw(martix, x + offsetplus, y, offset);
    draw(martix, x + offset, y + offset, offset);
    draw(martix, x, y + offsetplus, offset);
    draw(martix, x + offsetplus, y + offsetplus, offset);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        if (n == -1) break;
        int m = 1;
        for (int i = 1; i < n; ++i) m *= 3;
        vector<string> martix(m, string(m, ' '));

        draw(martix, 0, 0, m);
        for (const auto& row : martix) cout << row << '\n';
        cout << '-' << '\n';
    }
    return 0;
}
