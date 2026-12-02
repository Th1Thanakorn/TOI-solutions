#include <bits/stdc++.h>

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,q;
    cin>>n>>q;
    vector<int> a(n);
    for(auto &x:a) cin>>x;

    int to=sqrtl(n);

    vector<vector<vector<int>>> pref(to+1);
    for(int m=1; m<=to; ++m){
        pref[m].resize(m);
        for(int i=0; i<m; ++i){
            pref[m][i].reserve((n-1-i)/m+2);
            int s=0;
            pref[m][i].push_back(0);
            for(int j=0; i+j*m<n; ++j){
                s+=a[i+j*m];
                pref[m][i].push_back(s);
            }
        }
    }

    for(int i=0; i<q; ++i){
        int l,m,r;
        cin>>l>>m>>r;
        --l; --r;

        if(m<=to){
            int res=l%m;
            int left=(l-res)/m;
            int right=(r-res)/m;

            int sl=pref[m][res][left];
            int sr=pref[m][res][right+1];
            cout<<sr-sl<<' ';
        }
        else{
            int s=0;
            for(int j=l; j<=r; j+=m){
                s+=a[j];
            }
            cout<<s<<' ';
        }
    }
    return 0;
}
