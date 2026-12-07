#include <bits/stdc++.h>
#define int long long int

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n;
    cin>>n;
    vector<int> a(n);
    vector<int> b(n);
    for(auto &x:a) cin>>x;
    for(auto &x:b) cin>>x;
    sort(a.begin(), a.end());
    sort(b.rbegin(), b.rend());

    int mn=LLONG_MAX;
    int mx=LLONG_MIN;
    for(int i=0; i<n; ++i){
        int t=a[i]+b[i];
        mn=min(mn,t);
        mx=max(mx,t);
    }
    cout<<mx-mn;
    return 0;
}