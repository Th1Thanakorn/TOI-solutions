#include <bits/stdc++.h>
#define int long long int

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n;
    cin>>n;
    vector<int> c(n);
    vector<int> p(n);
    vector<pair<int,int>> a(n);

    int mnc=LLONG_MAX;
    for(auto &x:c) {
        cin>>x;
        mnc=min(x,mnc);
    }
    for(int i=0; i<n; ++i) {
        cin>>p[i];
        a[i]={p[i],c[i]};
    }

    sort(a.begin(), a.end(), [&](auto &u, auto &v) {return u.first<v.first;});

    vector<int> pref(n+1,0);
    vector<int> pref2(n+1,0);
    for(int i=0; i<n; ++i){
        pref[i+1]=pref[i]+a[i].first;
        pref2[i+1]=pref2[i]+a[i].second;
    }

    int bstp=-1;
    int cnt=LLONG_MAX;
    for(int i=0; i<n; ++i){
        int h=min(mnc,a[i].first);
        int below=i;
        int above=n-i;

        int s_below=pref[below];
        int s_above=pref[n]-pref[below]+pref2[below]-h*n;
        int cost=s_below+s_above;
    
        if(cost<cnt){
            cnt=cost;
            bstp=h;
        }
        if(a[i].first>mnc) break;
    }

    cout<<bstp<<' '<<cnt;
    return 0;
}