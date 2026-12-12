#include <iostream>
#include <vector>
#include <math.h>
#include <algorithm>
using namespace std;
int direction (int a, int b) {
  return abs(a - b);
}
int main()
{
  int q;
  cin >> q;

  while(q--) {
    int A, B, C, K;
    cin >> A >> B >> C >> K;
    vector <int> bots(3);
    bots[0] = A;
    bots[1] = B;
    bots[2] = C;
    sort(bots.begin(), bots.end());

    int min = direction(bots[0],bots[1]) + direction(bots[1],bots[2]) + direction(bots[0], bots[2]);
    for(int i = -K; i <= K; i++) {
      for(int j = 0; j < 3; j++) {
        bots[j] += i;
        sort(bots.begin(), bots.end());
        int sum = direction(bots[0], bots[1]) + direction(bots[1], bots[2]) + direction(bots[0], bots[2]);
        if(min > sum) min = sum;
        bots[j] -= i;
      }
    }
    cout << min << endl;
  }

  return 0;
}
