#include <bits/stdc++.h>
using namespace std;
#define siz(x) ((int)(x).size())

#ifdef LOCAL
#include "debug.h"
#else
#define debug(...)
#endif

using i64 = long long;
using u64 = unsigned long long;

const int N = 1e6;
vector <vector <int>> uoc(N + 10);
void demuoc(){
    for(int i = 1; i <= N + 5; ++i){
        for(int j = i; j <= N + 5; j+=i){
            uoc[j].push_back(i);
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    
    auto a = clock();
    demuoc();
    auto b = clock();
    debug((b - a) / 1E6);

    return 0;
}