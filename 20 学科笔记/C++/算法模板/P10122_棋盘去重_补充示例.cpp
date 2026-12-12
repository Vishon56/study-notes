#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 检查一条线，按奶牛身份或队伍身份做标记，不按获胜线数累加。
void recordLine(char a, char b, char c,
                vector<int>& single, vector<vector<int>>& team) {
    vector<int> seen(26, 0);
    seen[a - 'A'] = 1;
    seen[b - 'A'] = 1;
    seen[c - 'A'] = 1;

    vector<int> members;
    for (int i = 0; i < 26; i++) {
        if (seen[i]) members.push_back(i);
    }

    if (members.size() == 1) {
        single[members[0]] = 1;
    } else if (members.size() == 2) {
        // 扫描顺序保证较小字母在前，AB 和 BA 记录在同一位置。
        team[members[0]][members[1]] = 1;
    }
}

vector<int> countWinners(const vector<string>& board) {
    vector<int> single(26, 0);
    vector<vector<int>> team(26, vector<int>(26, 0));

    for (int i = 0; i < 3; i++) {
        recordLine(board[i][0], board[i][1], board[i][2], single, team);
        recordLine(board[0][i], board[1][i], board[2][i], single, team);
    }
    recordLine(board[0][0], board[1][1], board[2][2], single, team);
    recordLine(board[0][2], board[1][1], board[2][0], single, team);

    int singleCount = 0;
    int teamCount = 0;
    for (int i = 0; i < 26; i++) {
        singleCount += single[i];
        for (int j = i + 1; j < 26; j++) {
            teamCount += team[i][j];
        }
    }
    return {singleCount, teamCount};
}

int main() {
    vector<string> board(3);
    for (auto& row : board) cin >> row;

    vector<int> answer = countWinners(board);
    cout << answer[0] << '\n' << answer[1] << '\n';
    return 0;
}
