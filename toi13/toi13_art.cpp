#include <bits/stdc++.h>
#define int long long int

using namespace std;

struct Rect {
    int s,h,w,o;

    void input() {
        cin>>s>>h>>w>>o;
    }
};

class SegTree {
public:
    vector<int> segtree;
    int sz;

    SegTree(int sz) : sz(sz) {
        segtree.assign(4*sz,0);
    }

    void update(int cur, int l, int r, int idx, int val) {
        if(l==r){
            segtree[cur]+=val;
            return;
        }
        int mid=l+(r-l)/2;
        if(idx<=mid) update(cur*2+1, l, mid, idx, val);
        else update(cur*2+2, mid+1, r, idx, val);
        segtree[cur]=segtree[cur*2+1]+segtree[cur*2+2];
    }

    int find(long long t) {
        if(segtree[0]<=t) return -1;
        int cur=0;
        int l=0, r=sz-1;
        while (l<r) {
            int mid=l+(r-l)/2;
            int ls=segtree[cur*2+1];

            if (ls>t) {
                cur=cur*2+1;
                r=mid;
            }
            else {
                t-=ls;
                cur=cur*2+2;
                l=mid+1;
            }
        }
        return l;
    }
};

int32_t main() {
    int n,t;
    cin>>n>>t;

    vector<int> h(n);
    vector<Rect> rect(n);
    vector<pair<int,int>> events;
    events.reserve(2*n);

    for(int i=0; i<n; ++i){
        rect[i].input();
        h[i]=rect[i].h;
        events.push_back({rect[i].s,i});
        events.push_back({rect[i].s+rect[i].w,i});
    }

    sort(events.begin(), events.end());
    sort(h.begin(), h.end());
    h.erase(unique(h.begin(),h.end()), h.end());
    auto idx=[&](int x)->int {
        return lower_bound(h.begin(), h.end(), x)-h.begin();  
    };
    int k=h.size();
    SegTree seg(k);
    
    vector<bool> vis(n,false);
    int ans=0;

    for (int i=0; i<(int)events.size();) {
        int pos=events[i].first;

        int j=i;
        while (j<(int)events.size() && events[j].first==pos) ++j;

        for (int l=i; l<j; ++l) {
            int id=events[l].second;
            vis[id]=!vis[id];
            if (vis[id]) seg.update(0, 0, k-1, idx(rect[id].h), rect[id].o);
            else seg.update(0, 0, k-1, idx(rect[id].h), -rect[id].o);
        }

        if (j==(int)events.size()) break;
        int dx=events[j].first-pos;
        int dy=0;
        int need=seg.segtree[0]-t;
        if (need>=0) {
            if (need==0) {
                int b=seg.find(0);
                dy=(b==-1?(int)1e6:h[b]);
            }
            else {
                int a=seg.find(need-1);
                int b=seg.find(need);
                if (a!=b) {
                    if (b==-1) dy=(int)1e6-h[a];
                    else dy=h[b]-h[a];
                }
            }
        }

        ans+=dx*dy;
        i=j;
    }

    cout<<ans;
    return 0;
}
