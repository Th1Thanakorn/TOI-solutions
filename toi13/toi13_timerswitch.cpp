#include <bits/stdc++.h>
#define int long long int

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n;
    string s;
    cin>>n>>s;

    vector<int> a;
    a.reserve(n);
    for(int i=0; i<n; ++i){
        if(s[i]=='1') a.push_back(i);
    }

    if(a.size()==0) {
        cout<<1;
    }
    else{
        a.push_back(n+a[0]);
        vector<int> d;
        for(int i=0; i<(int)a.size()-1; ++i){
            d.push_back(a[i+1]-a[i]);
        }

        int t=d.size();
        vector<int> dp(t,0);
        for(int i=1; i<t; ++i){
            int j=dp[i-1];
            while(j>0&&d[i]!=d[j]){
                j=dp[j-1];
            }
            if(d[i]==d[j]){
                ++j;
            }
            dp[i]=j;
        }

        int p=t-dp[t-1];
        if(t%p!=0) p=t;
        cout<<a[p]-a[0];
    }
    return 0;
}
