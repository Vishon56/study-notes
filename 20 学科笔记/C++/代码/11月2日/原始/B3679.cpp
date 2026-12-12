#include <iostream>
#include <vector>
#include <algorithm>
#include <math.h>

using namespace std;

int disstance(int x1, int x2, int y1,int y2) {
    return sqrt(pow(x1 - x2, 2)+pow(y1 - y2, 2));
}

int main() {
    int n, k, t; // n密码机 k求生者 T监管者的出生点数量
    cin >> n >> k >> t;
    

   vector <tuple<int, int, bool>> pas(n);
   using TIIB = tuple<int, int, bool>;

    for(auto & [x, y, _] : pas) cin >> x >> y;

    while(k--) {
        int xi,yi;
        cin >> xi >> yi;
        for(auto & [x, y, withSur]: pas) {
            if(xi == x && yi == y) {
                withSur = true;
                break;
            }
        }
    }


    int cnt = 0;
    while(t--) {
        int xi, yi;
        cin >> xi >> yi;
        int maxDis = 0;
        int withSurvivor = false;
        //get<i>从0开始
        cnt += get<2>(*max_element(pas.begin(), pas.end(),[&](TIIB &a, TIIB &b){
            auto &[ax, ay, _] = a;
            auto &[bx, by, __] = b;

            int dista = pow(ax - xi, 2) + pow(ay - yi, 2);
            int distb = pow(bx - xi, 2) + pow(by - yi, 2);
            return dista < distb;
        }));

    //     for (auto &[x, y, withS] : pas) {
    //         int dist = pow(x - xi, 2) + pow(y - yi, 2);
    //         if (dist > maxDis) {
    //             maxDis = dist;
    //             withSurvivor = withS;
    //         }
    //     }
    //     cnt += withSurvivor;
    // }

    cout << cnt << endl;
    return 0;
}