#include <iostream>
#include <vector>
#include <cstdint>
#include <set>
#define int uint16_t

using namespace std;

int n,m;

void solve(int i, int j, set<int> &si, set<int> &sj, vector<vector<bool>> &a, int &cnt){
    a[i][j]=0;

    if(i+1<n && a[i+1][j]){
        si.insert(i+1);
        ++cnt;
        solve(i+1,j,si,sj,a,cnt);
    }
    if(i>0 && a[i-1][j]){
        si.insert(i-1);
        ++cnt;
        solve(i-1,j,si,sj,a,cnt);
    }
    if(j>0 && a[i][j-1]){
        sj.insert(j-1);
        ++cnt;
        solve(i,j-1,si,sj,a,cnt);
    }
    if(j+1<m && a[i][j+1]){
        sj.insert(j+1);
        ++cnt;
        solve(i,j+1,si,sj,a,cnt);
    }
}

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    cin>>m>>n;

    vector<vector<bool>> a(n,vector<bool>(m));
    char tmp;
    for(int i=0; i<n; ++i){
        for(int j=0; j<m; ++j){
            cin>>tmp;
            a[i][j]=(tmp=='1');
        }
    }

    int x=0, y=0, z=0;

    for(int i=0; i<n; ++i){
        for(int j=0; j<m; ++j){
            if(a[i][j]){
                set<int> si={i};
                set<int> sj={j};
                int cnt=1;
                solve(i,j,si,sj,a,cnt);
                if(si.size()!=sj.size()) {
                    ++z;
                }
                else if(si.size()*si.size()==cnt) {
                    ++x;
                }
                else{
                    ++y;
                }
            }
        }
    }

    cout<<x<<' '<<y<<' '<<z;
    return 0;
}
