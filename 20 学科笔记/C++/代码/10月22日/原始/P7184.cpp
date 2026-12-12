#include <iostream>
#include <string>
#include <vector>


using namespace std;
bool isWin(char a, char b) { // whether a beat b
    if((a == 'S'&&b == 'P')||(a == 'P'&&b == 'R')||(a == 'R'&&b == 'S')) {
        return true;
    }
    else return false;
}
bool isTie(char a, char b) { // whether a beat b
    if(a == b) {
        return true;
    }
    else return false;
}
void score_sven(string &sven,vector<vector<char>> &friends) {
    int sven_score = 0;
    int maxi = 0;
    string SPR = "SPR";
    
    for(int i = 0;i < sven.size(); i++) {//列
        vector<int> scores(3);
        for(int j =0; j < friends.size(); j++) {//行 friend[j].size才是列
            if(isWin(sven[i], friends[j][i])) sven_score += 2;
            else if(isTie(sven[i], friends[j][i])) sven_score += 1;
            for(int k = 0;k < 3; k ++) {
               scores[k] += 2 * isWin(SPR[k], friends[j][i])
             + isTie(SPR[k], friends[j][i]);
            }    
        }
        maxi += max(scores[0], max(scores[1], scores[2]));
     }
    cout << sven_score << endl;
    cout << maxi << endl;
    return;
}

int main() {
    int r;
    cin >> r;
    string sven;
    cin >> sven;
    int n;
    cin >> n;

    vector<vector<char>> friends(n, vector<char> (r)); // n行r列
    for(auto &x : friends) {
        for (auto &y : x) { //引用
            cin >> y;
        }
    }

    
    score_sven(sven, friends);
    return 0;
}
