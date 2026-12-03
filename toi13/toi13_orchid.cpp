#include <bits/stdc++.h>
#define int long long int

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n;
    cin>>n;
    vector<int> a(n);
    for(auto &x:a) cin>>x;

    vector<int> dp;
    for(auto &x:a) {
        auto it=upper_bound(dp.begin(), dp.end(), x);
        if(it==dp.end()) dp.push_back(x);
        else *it=x;
    }
    cout<<n-(int)dp.size();
    return 0;
}
