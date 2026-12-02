#include <bits/stdc++.h>

using namespace std;
using ll = long long;

const int INF=2e9;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,m;
    cin>>n>>m;
    char grid[n][m];
    bool vis[n][m];
    int dist[n][m];

    vector<pair<int,int>> v;
    queue<pair<int,int>> q;
    for(int i=0; i<n; ++i){
        for(int j=0; j<m; ++j){
            cin>>grid[i][j];
            vis[i][j]=false;
            dist[i][j]=INF;
            if(grid[i][j]=='X'){
                q.push({i,j});
                vis[i][j]=true;
                dist[i][j]=0;
            }
            if(grid[i][j]=='A'){
                v.push_back({i,j});
            }
        }
    }

    int dx[4]={-1,1,0,0};
    int dy[4]={0,0,1,-1};
    
    while(!q.empty()){
        int i=q.front().first;
        int j=q.front().second;
        q.pop();
        for(int k=0; k<4; ++k){
            int x=dx[k], y=dy[k];
            if(i+x<0||i+x>=n||j+y<0||j+y>=m) continue;
            if(grid[i+x][j+y]=='W') continue;
            if(!vis[i+x][j+y]){
                q.push({i+x,j+y});
                dist[i+x][j+y]=min(dist[i+x][j+y],dist[i][j]+1);
                vis[i+x][j+y]=true;
            }
        }
    }
    
    int cnt=0;
    ll ans=0;
    for(auto &x:v){
        if(dist[x.first][x.second]!=INF) {
            ++cnt;
            ans+=dist[x.first][x.second]<<1;
        }
    }
    cout<<cnt<<' '<<ans;
    return 0;
}
