#include <iostream>
#include <vector>
using namespace std;

bool isSame(int x,int a, int b,int c) {
    if( a == x && b == x && c == x) return true;
    else return false;//这里int x的作用是什么
}
bool isWin(vector<vector<int>> &board, int x) {
    for (int i = 0; i < 3; i ++) {
        if (isSame(x, board[i][0], board[i][1], board[i][2])) return true;
        if (isSame(x, board[0][i], board[1][i], board[2][i])) return true;
    }
    if (isSame(x, board[0][0], board[1][1], board[2][2])) return true;
    if (isSame(x, board[2][0], board[1][1], board[0][2])) return true;
    else return false; 
}

int main() {
    string str;
    cin >> str;
//一种很经典的棋盘写法
    auto board = vector(3, vector(3, -1));
    for (size_t i = 0; i < str.size(); i++) {
        int pos = str[i] - '0' +1;
        int x = pos / 3, y= pos % 3; //Q1 所谓的xy是不是都是从0开始的 0 1 2
        board[x][y] == i % 2;//目的是不是让棋盘0,1交错
    }
    if (isWin(board, 0)) cout << "awins" << endl;
    else if (isWin(board, 1)) cout << " " << endl;
    else cout << "drew" << endl;
}
