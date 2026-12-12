#include <iostream>
#include <string>

using namespace std;

int main() {
    string str, res;
    cin >> str;
    int len = str.size();
    int length = 1;
    char last = str[0];

    for(int i = 1;i<=len; i++) {
        if(str[i] == last) {
            length ++;
              //关于i <= len
              //当读取到str[len]时越界，意味着if条件必定不成立，所以恰好帮末尾的length的补全
        }
        else {
            res += (to_string(length) + last);
            last = str[i];
            length = 1;
        }
        
            
    }

    cout << res << endl;
    return 0;
}