#include <bits/stdc++.h>
#define int long long int

using namespace std;

const int INF=LLONG_MAX;

struct Edge{
    int u,v,w;
};

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,start,dest,m;
    cin>>n>>start>>dest>>m;

    vector<Edge> edges;
    edges.reserve(2*m);
    for(int i=0; i<m; ++i){
        int u,v,w;
        cin>>u>>v>>w;
        edges.push_back({u,v,w});
    }

    vector<vector<int>> dp(n, vector<int>(n+1,INF));
    dp[start][0]=0;

    for(int i=1; i<=n; ++i){
        for(auto &e:edges){
            if(dp[e.u][i-1]!=INF){
                dp[e.v][i]=min(dp[e.v][i],dp[e.u][i-1]+e.w);
            }
        }
    }

    vector<pair<int,int>> nl;
    for(int i=1; i<=n; ++i){
        if(dp[dest][i]!=INF) nl.push_back({dp[dest][i],i-1});
    }

    int q;
    cin>>q;
    while(q--){
        int h; cin>>h;
        int ans=INF;
        for(auto &x:nl) ans=min(ans, x.first+x.second*h);
        cout<<ans<<' ';
    }

    return 0;
}