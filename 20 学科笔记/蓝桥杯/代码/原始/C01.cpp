#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main()
{
  int N;
  long long K;
  int sum = 0;
  int max = 0;
  int waitings = 0;
  long long max_num = 0;

  cin >> N >> K;
  vector<long long> a(N);

  for(int j = 0;j<N;j++) {
    cin >> a[j];
  }
  for(int i = 0;i<N;i++) {
    max_num = std::max(max_num, a[i] + waitings);
    
    if(a[i]+waitings<=K) {
      sum += a[i] + waitings;
      waitings = 0;
    }
    else{
      sum += K;
      waitings += a[i]- K;   }
    
  }
    cout << "waitings people is" << waitings << endl;
    cout << "the max queue is" << max_num << endl;
  return 0;
}