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
        string sentense;
        getline(cin, sentense);
    while (k--) {
        int pos_left = sentense.find("{");
        while (pos_left != -1) {
            int pos_right = sentense.find("}");
            string name = sentense.substr(pos_left + 1,pos_right - pos_left + 1);
            int value0 = 0;
            for (int i = 0;i<n;i++) {
                if (name == str[i]) {
                    value0 = value[i];
                    break;
                }
            }
            sentense.replace(pos_left, pos_right -pos_left + 1,to_string(value0));
            pos_left = sentense.find("{", pos_left +1);
        }
        cout << sentense << endl;

    }
    return 0;
}