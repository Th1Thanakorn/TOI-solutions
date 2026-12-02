#include <bits/stdc++.h>
#define int long long int

using namespace std;
using pii = pair<int,int>;

const int INF=LLONG_MAX;

void solve(vector<vector<pii>> &adj, vector<int> &dist, int start){
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    pq.push({0,start});
    while(!pq.empty()){
        int cur_dist=pq.top().first;
        int u=pq.top().second;
        pq.pop();
        if(cur_dist>dist[u]) continue;
        for(auto &x:adj[u]){
            int v=x.first;
            int w=x.second;
            if(cur_dist+w<dist[v]){
                dist[v]=cur_dist+w;
                pq.push({dist[v],v});
            }
        }
    }
}

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,m;
    cin>>n>>m;
    int x,y,z;
    cin>>x>>y>>z;

    vector<vector<pii>> adj(n);
    for(int i=0; i<m; ++i){
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    vector<int> dist1(n,INF);
    vector<int> dist2(n,INF);
    dist1[x]=0;
    dist2[y]=0;

    solve(adj,dist1,x);
    solve(adj,dist2,y);

    vector<int> v;
    for(int i=0; i<n; ++i) {
        if(dist1[i]<=z){
            v.push_back(i);
        }
    }

    int besti=-1;
    int bestd=INF;
    for(auto &x:v){
        if(bestd>dist2[x]){
            bestd=dist2[x];
            besti=x;
        }
    }

    cout<<besti<<' '<<dist1[besti]<<' '<<bestd;
    return 0;
}
