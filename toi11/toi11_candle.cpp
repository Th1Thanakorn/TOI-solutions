#include <iostream>
#include <vector>
#include <stack>
#include <cstdint>

using namespace std;

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m;
    cin>>n>>m;

    vector<vector<bool>> a(n, vector<bool>(m));

    char tmp;
    for(int i=0; i<n; ++i){
        for(int j=0; j<m; ++j){
            cin>>tmp;
            a[i][j]=(tmp=='1');
        }
    }

    stack<pair<int,int>> st;

    int dx[8]={0,0,1,-1,1,-1,1,-1};
    int dy[8]={1,-1,0,0,1,1,-1,-1};

    int32_t cnt=0;

    for(int i=0; i<n; ++i){
        for(int j=0; j<m; ++j){
            if(a[i][j]){
                st.push({i,j});
                a[i][j]=0;
                ++cnt;
            }

            while(!st.empty()){
                int x=st.top().first;
                int y=st.top().second;
                st.pop();

                for(int k=0; k<8; ++k){
                    int nx=x+dx[k];
                    int ny=y+dy[k];

                    if(nx<0||ny<0||nx>=n||ny>=m) continue;

                    if(a[nx][ny]){
                        a[nx][ny]=0;
                        st.push({nx,ny});
                    }
                }
            }
        }
    }

    cout<<cnt;
    return 0;
}
