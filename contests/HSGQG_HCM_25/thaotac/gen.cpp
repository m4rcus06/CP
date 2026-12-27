#include<bits/stdc++.h>
using namespace std;

const string NAME = "thaotac";

const int TEST = 999;

mt19937 rng(21321);
mt19937 rng2(chrono::steady_clock::now().time_since_epoch().count());

int rnd(int l, int r){
    return abs((int)rng() % (r - l + 1)) + l;
}

// Hàm này được dùng để tạo ra test
void generate_test(){
    ofstream inp((NAME + ".inp").c_str());
    // sinh test ở đây
    int n = rnd(1, 5), q = rnd(1, 5);
    inp << n << ' ' << q << '\n';
    for (int i = 1; i <= n; ++i) inp << rnd(1, 10) << ' ';
    inp << '\n';
    for (int i = 1; i <= q; ++i) {
        int l = rnd(1, n), r = rnd(1, n);
        if (l > r) swap(l, r);
        inp << l << ' ' << r << '\n';
    }
    inp.close();
}

bool check_test(){
    if(system(("diff " + NAME + ".out " + NAME + ".ans").c_str()) != 0){
        return 0;
    }
    else{
        return 1;
    }
}

bool general_check_test(){
    // Ta nhập vào outpthaotacut từ file output được sinh ra từ
    ifstream out1((NAME + ".out").c_str());
    ifstream out2((NAME + ".ans").c_str());
    // nhập vào dữ liệu của 2 file và check xem output của file .out có thỏa mãn không
}

void process(){
    for(int itest = 1; itest <= TEST; itest++){
        generate_test();
        system(("./" + NAME).c_str());
        system(("./" + NAME + "_trau").c_str());
        bool ok = check_test();
        if(!ok){
            cout << "TEST " << itest << ": WA\n";
            exit(0);
        }
        else{
            cout << "TEST " << itest << ": AC\n";
        }
    }
}

signed main(){
    process();
}