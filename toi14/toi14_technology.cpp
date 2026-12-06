#include <bits/stdc++.h>
#define int long long int

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,k,t;
    cin>>n>>k>>t;

    vector<vector<int>> par(n);
    vector<vector<int>> level(k);
    for(int i=0; i<n; ++i){
        int lvl,t;
        cin>>lvl>>t;
        --lvl;
        level[lvl].push_back(i);
        for(int j=0; j<t; ++j){
            int u; cin>>u;
            --u;
            par[i].push_back(u);
        }
    }

    vector<int> vis(n,0);
    int cnt=0;
    int max_k=-1;
    bool cyc=false;
    for(int i=0; i<k; ++i){
        if(cnt>t) break;
        if(cyc) break;

        int cur_cnt=0;
        for(auto &x:level[i]){
            if(vis[x]) continue;
            stack<pair<int,int>> st;
            vis[x]=1;
            ++cur_cnt;
            st.push({x,0});
            while(!st.empty()) {
                int node=st.top().first;
                int &idx=st.top().second;

                if(idx==(int)par[node].size()){
                    vis[node]=2;
                    st.pop();
                    continue;
                }
                int y=par[node][idx++];
                if(vis[y]==1){
                    cyc=true;
                    break;
                }
                if(vis[y]==0){
                    vis[y]=1;
                    ++cur_cnt;
                    st.push({y,0});
                }
            }
            if(cyc) break;
        }
        cnt+=cur_cnt;
        if(cnt<=t && !cyc){
            max_k=max(max_k, i+1);
        }
    }

    cout<<max_k;
    return 0;
}
