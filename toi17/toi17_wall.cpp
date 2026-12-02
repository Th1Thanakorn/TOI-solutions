#include <bits/stdc++.h>
#define int long long int

using namespace std;

void fill(vector<vector<char>> &v, int r, int c, int i, int j) {
    v[i][j]='#';
    if(i<r-1&&v[i+1][j]=='.') fill(v,r,c,i+1,j);
    if(i>0&&v[i-1][j]=='.') fill(v,r,c,i-1,j);
    if(j<c-1&&v[i][j+1]=='.') fill(v,r,c,i,j+1);
    if(j>0&&v[i][j-1]=='.') fill(v,r,c,i,j-1);
}

int dfs(vector<vector<char>> &v, int r, int c, int i, int j){
    v[i][j]='Y';
    int cnt=0;
    if(v[i-1][j]=='#') ++cnt;
    if(v[i+1][j]=='#') ++cnt;
    if(v[i][j-1]=='#') ++cnt;
    if(v[i][j+1]=='#') ++cnt;

    if(i<r-1&&v[i+1][j]=='X') cnt+=dfs(v,r,c,i+1,j);
    if(i>0&&v[i-1][j]=='X') cnt+=dfs(v,r,c,i-1,j);
    if(j<c-1&&v[i][j+1]=='X') cnt+=dfs(v,r,c,i,j+1);
    if(j>0&&v[i][j-1]=='X') cnt+=dfs(v,r,c,i,j-1);
    return cnt;
}

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int r,c;
    cin>>r>>c;
    
    vector<vector<char>> grid(r,vector<char>(c));
    for(int i=0; i<r; ++i){
        for(int j=0; j<c; ++j){
            cin>>grid[i][j];
        }
    }

    fill(grid,r,c,0,0);

    int ans=0;
    for(int i=0; i<r; ++i){
        for(int j=0; j<c; ++j){
            if(grid[i][j]=='X'){
                ans=max(ans,dfs(grid,r,c,i,j));
            }
        }
    }
    cout<<ans;
    return 0;
}