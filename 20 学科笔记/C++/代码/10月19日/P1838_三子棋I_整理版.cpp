#include <iostream>
#include <string>
#include <vector>
using namespace std;

// player 是本次要检查的玩家：0 表示小 a，1 表示 uim。
bool isSame(int player, int a, int b, int c) {
    return a == player && b == player && c == player;
}

// 只读取棋盘，用 const 引用避免复制，也避免误改棋盘。
bool isWin(const vector<vector<int>>& board, int player) {
    for (int i = 0; i < 3; i++) {
        if (isSame(player, board[i][0], board[i][1], board[i][2])) return true;
        if (isSame(player, board[0][i], board[1][i], board[2][i])) return true;
    }
    if (isSame(player, board[0][0], board[1][1], board[2][2])) return true;
    if (isSame(player, board[2][0], board[1][1], board[0][2])) return true;
    return false;
}

int main() {
    string str;
    cin >> str;

    // 三行，每行三个 -1；-1 表示空格。
    vector<vector<int>> board(3, vector<int>(3, -1));
    for (size_t i = 0; i < str.size(); i++) {
        int pos = str[i] - '0' - 1;  // 题目编号 1~9 转为下标 0~8。
        int row = pos / 3;
        int col = pos % 3;
        int player = static_cast<int>(i % 2); // 0、1、0、1……
        board[row][col] = player;
    }

    if (isWin(board, 0)) cout << "xiaoa wins." << '\n';
    else if (isWin(board, 1)) cout << "uim wins." << '\n';
    else cout << "drew." << '\n';
    return 0;
}
