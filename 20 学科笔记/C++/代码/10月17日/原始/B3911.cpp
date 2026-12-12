#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector <string> str(n); // a b c d
    vector <int> value(n);
    for (int i = 0;i<n;i++) {
        cin >> str[i] >> value[i];
    }

    while (k--) {
        string sentense;
        getline(cin, sentense);
        int pos_left = sentense.find("{");
        int pos_right = sentense.find("}");

        int word_len = pos_right - pos_left + 1;
        for(int i = 0;i < n;i ++) {
            if(sentense.substr(pos_left + 1,word_len) == str[i]) {
                sentense.erase(pos_left + 1,word_len);
                sentense.insert(pos_left, to_string(value[i]));
                cout << sentense << endl;
            }
        }
       
    }
    return 0;
}