#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int t,q;
    cin>>t>>q;
    map<vector<pair<int,int>>,int> mp;
    while(t--){
        int n; cin>>n;
        vector<pair<int,int>> v;
        v.resize(n-1);
        for(int i=0; i<n-1; ++i){
            int x,y;
            cin>>x>>y;
            if(x>y) swap(x,y);
            v[i]={x,y};
        }
        sort(v.begin(), v.end());
        mp[v]++;
    }

    while(q--){
        int n; cin>>n;
        vector<pair<int,int>> v;
        v.resize(n-1);
        for(int i=0; i<n-1; ++i){
            int x,y;
            cin>>x>>y;
            if(x>y) swap(x,y);
            v[i]={x,y};
        }
        sort(v.begin(), v.end());
        cout<<mp[v]<<'\n';
    }
    return 0;
}
