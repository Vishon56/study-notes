#include <algorithm>
#include <cstring>
#include <iostream>
using namespace std;

int main() {
    char original[100];
    char reversed[100];

    cin.getline(original, sizeof(original));
    strcpy(reversed, original);

    int len = static_cast<int>(strlen(reversed));
    reverse(reversed, reversed + len);

    cout << (strcmp(original, reversed) == 0 ? "yes" : "no")
              << '\n';
    return 0;
}
