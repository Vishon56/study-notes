#include <iostream>
#include <string.h>

using namespace std;

int main() {
    char str[30000];
    int len = strlen(str);

    cin.getline(str, 30000);

    char longlen[101], shortlen[101];
    char del[] = {' ', ',', '.'};
    auto token = strtok(del, str);
    while (token != NULL) {
        token = strtok(del, str);
    }

    strcpy(longlen, token);
    strcpy(shortlen, token);

    // char *token = strtok

    // for(int i = 0;i < len;i++) {

    // }

    return 0;
}
