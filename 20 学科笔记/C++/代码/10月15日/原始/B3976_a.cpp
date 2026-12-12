#include <iostream>
#include <string>
using namespace std;

int main() {
    string s1;
    getline(cin, s1);
    
    string correct;
    for(auto & pos : s1) {
        if((pos >='A' && pos <='Z')||(pos >= 'a' && pos <= 'z')) {
            correct += pos;
        }
    }
    
    cout << correct << endl;
    return 0;
}