#include <bits/stdc++.h>
#define int long long int

using namespace std;
using pii = pair<int,int>;
using tiii = tuple<int,int,int,int>;

const int INF=2e9;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n;
    cin>>n;
    vector<int> p(n);
    for(auto &x:p) cin>>x;

    int s,d,f,m;
    cin>>s>>d>>f>>m;
    --s; --d;

    vector<vector<pii>> adj(n);
    for(int i=0; i<m; ++i){
        int u,v,w;
        cin>>u>>v>>w;
        --u; --v;
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    vector<vector<vector<int>>> dp(n, vector<vector<int>>(f+1, vector<int>(2,INF)));
    priority_queue<tiii, vector<tiii>, greater<tiii>> pq;
    for(int i=0; i<=f; ++i){
        dp[s][i][0]=p[s]*i;
        dp[s][i][1]=0;
        pq.push({dp[s][i][0],i,s,0});
        pq.push({dp[s][i][1],i,s,1});
    }

    while(!pq.empty()) {
        int cost=get<0>(pq.top());
        int fuel=get<1>(pq.top());
        int u=get<2>(pq.top());
        int used=get<3>(pq.top());

        pq.pop();
        if(cost>dp[u][fuel][used]) continue;
        for(auto &[v,w]:adj[u]){
            if(fuel<w) continue;

            if(used==0){
                for(int i=fuel; i<=f; ++i){
                    if(cost<dp[v][i][1]){
                        dp[v][i][1]=cost;
                        pq.push({cost,i,v,1});
                    }
                }
            }

            int nf=fuel-w;
            int j=0;
            for(int i=nf; i<=f; ++i){
                int nc=cost+j*p[v];
                if(nc<dp[v][i][used]){
                    dp[v][i][used]=nc;
                    pq.push({dp[v][i][used],i,v,used});
                }
                ++j;
            }
        }
    }

    int ans=INF;
    for(int i=0; i<=f; ++i){
        int price=(f-i)*p[d];
        ans=min(ans, price+dp[d][i][1]);
        ans=min(ans, dp[d][i][0]);
    }
    cout<<ans;
    return 0;
}
