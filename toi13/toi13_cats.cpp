#include <bits/stdc++.h>

using namespace std;

class SegTree {
public:
    vector<int> segtree;
    int sz;

    SegTree(int sz) : sz(sz) {
        segtree.assign(4*sz, INT_MIN);
    }

    void build(int cur, int l, int r, vector<int> &a) {
        if(l==r) {
            segtree[cur]=a[l];
            return;
        }
        int mid=l+(r-l)/2;
        build(cur*2+1, l, mid, a);
        build(cur*2+2, mid+1, r, a);
        segtree[cur]=max(segtree[cur*2+1],segtree[cur*2+2]);
    }

    int query(int cur, int l, int r, int ql, int qr) {
        if(ql<=l&&r<=qr) return segtree[cur];
        int mid=l+(r-l)/2;
        int res=INT_MIN;
        if(ql<=mid) res=max(res,query(cur*2+1,l,mid,ql,qr));
        if(qr>mid) res=max(res,query(cur*2+2,mid+1,r,ql,qr));
        return res;
    }
};

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n; 
    cin>>n;
    vector<int> a(n);
    vector<pair<int,int>> v(n);

    for(int i=0; i<n; ++i) {
        cin>>a[i];
        v[i]={a[i],i};
    }

    SegTree seg(n);
    seg.build(0,0,n-1,a);
    sort(v.begin(), v.end(), [](auto &a, auto &b) {
        if(a.first!=b.first) return a.first>b.first;
        return a.second<b.second;
    });

    int ans=0;
    for(int i=0; i<n;) {
        if(v[i].first<=ans) break;
        int j=i+1;
        while(j<n&&v[j].first==v[i].first) ++j;
        if(j-i>=2) {
            int l=v[i].second;
            int r=v[i+1].second;
            if(r-l>1) ans=max(ans,min(v[i].first,seg.query(0,0,n-1,l+1,r-1)));
        }
        i=j;
    }
    cout<<ans;
    return 0;
}
