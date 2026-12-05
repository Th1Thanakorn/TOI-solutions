#include <bits/stdc++.h>

using namespace std;

class SegTree {
public:
    vector<int> segtree;
    int sz;

    SegTree(int sz) : sz(sz) {
        segtree.assign(4*sz, -1e9);
    }

    void build(int cur, int l, int r, vector<int> &a){
        if(l==r) {
            segtree[cur]=a[l];
            return;
        }
        int mid=l+(r-l)/2;
        build(cur*2+1, l, mid, a);
        build(cur*2+2, mid+1, r, a);
        segtree[cur]=max(segtree[cur*2+1],segtree[cur*2+2]);
    }

    int query(int cur, int l, int r, int ql, int qr){
        if(l>qr||r<ql) return -1e9;
        if(ql<=l&&r<=qr) return segtree[cur];
        int mid=l+(r-l)/2;
        return max(query(cur*2+1,l,mid,ql,qr), query(cur*2+2,mid+1,r,ql,qr));
    }
};

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,q;
    cin>>n>>q;
    vector<int> a(n);
    for(auto &x:a) cin>>x;

    vector<pair<int,int>> pref;
    vector<int> ep;
    ep.reserve(n);
    pref.reserve(n);
    int s=0;
    for(int i=0; i<n; ++i){
        s+=a[i];
        pref.push_back({s,i+1});
    }
    sort(pref.begin(), pref.end());
    for(auto &x:pref){
        ep.push_back(x.second);
    }

    SegTree seg(n);
    seg.build(0,0,n-1,ep);

    while(q--){
        int x; cin>>x;
        pair<int,int> p={x,2e9};
        auto it=upper_bound(pref.begin(), pref.end(), p);
        if(it==pref.begin()){
            cout<<0<<'\n';
        }
        else{
            --it;
            int pos=it-pref.begin();
            cout<<seg.query(0,0,n-1,0,pos)<<'\n';
        }
    }
    return 0;
}
