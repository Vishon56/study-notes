#include <iostream>
#include <vector>
using namespace std;

void mercy(auto& square, int x, int y, int size) {
    if (size == 1) return;
    int half = size / 2;
    //对左上角的人进行mercy
    for (int i = x; i < x + half; i++) {
        for (int j = y; j < y + half; j++) {
            square[i][j] = 0;
        }
    }
    mercy(square, x + half, y, half);
    mercy(square, x, y + half, half);
    mercy(square, x + half, y + half, half);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    const int size = 1 << n;
    auto square = vector(size, vector(size, 1));
    mercy(square, 0, 0, size);

    for (const auto& row : square) {
        for (int value : row) {
            cout << value << ' ';
        }
        cout << '\n';
    }
    return 0;
}
