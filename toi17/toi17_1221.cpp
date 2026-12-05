#include <bits/stdc++.h>
#define int long long int

using namespace std;

struct Dist {
    int d,e;
};

const int INF=LLONG_MAX;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,m,q;
    cin>>n>>m>>q;

    vector<int> a(n);
    for(auto &x:a) cin>>x;

    vector<vector<Dist>> dp(n, vector<Dist>(n, {INF,0}));
    for(int i=0; i<n; ++i){
        dp[i][i]={0,0};
        for(int j=i+1; j<n; ++j){
            dp[i][j]=dp[j][i]={a[i]+a[j],1};
        }
    }
    for(int i=0; i<m; ++i) {
        int u,v,w;
        cin>>u>>v>>w;
        --u; --v;
        if(w<dp[u][v].d){
            dp[u][v]=dp[v][u]={w,1};
        }
    }

    for(int k=0; k<n; ++k){
        for(int i=0; i<n; ++i){
            for(int j=0; j<n; ++j){
                if(dp[i][k].d==INF || dp[k][j].d==INF) continue;
                int nd=dp[i][k].d+dp[k][j].d;
                int ne=dp[i][k].e+dp[k][j].e;
                if(nd<dp[i][j].d){
                    dp[i][j].d=nd;
                    dp[i][j].e=ne;
                }
                else if(nd==dp[i][j].d){
                    dp[i][j].e=max(dp[i][j].e,ne);
                }
            }
        }
    }

    while(q--){
        int u,v;
        cin>>u>>v;
        --u; --v;
        cout<<dp[u][v].d<<' '<<2*dp[u][v].e<<'\n';
    }
    return 0;
}
