#include <bits/stdc++.h>
#define int long long int

using namespace std;

struct Edge{
    int u,v,w;
};

class DSU {
public:
    vector<int> parent;
    int sz;

    DSU(int sz) : sz(sz) {
        parent.resize(sz);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        return (parent[x]==x?x:(parent[x]=find(parent[x])));
    }

    void unite(int u, int v) {
        int u_root=find(u);
        int v_root=find(v);
        if(u_root==v_root) return;
        if(u_root>v_root) swap(u_root,v_root);
        parent[u_root]=v_root;
    }
};

class SegTree{
public:
    vector<int> segtree;
    int sz;

    SegTree(int sz) : sz(sz) {
        segtree.assign(4*sz,LLONG_MAX);
    }

    void build(int cur, int l, int r, vector<int> &a) {
        if(l==r) {
            segtree[cur]=a[l];
            return;
        }
        int mid=l+(r-l)/2;
        build(cur*2+1, l, mid, a);
        build(cur*2+2, mid+1, r, a);
        segtree[cur]=min(segtree[cur*2+1], segtree[cur*2+2]);
    }

    int query(int cur, int l, int r, int ql, int qr) {
        if(l>qr||r<ql) return LLONG_MAX;
        if(ql<=l&&r<=qr) return segtree[cur];
        int mid=l+(r-l)/2;
        return min(query(cur*2+1, l, mid, ql, qr), query(cur*2+2, mid+1, r, ql, qr));
    }
};

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int n,e;
    cin>>n>>e;
    vector<Edge> edges(e);

    DSU dsu(n);

    for(int i=0; i<e; ++i){
        int u,v,w,r;
        cin>>u>>v>>w>>r;
        edges[i]={u,v,w};
        if(r==1){
            dsu.unite(u,v);
        }
    }

    int p;
    cin>>p;
    vector<pair<int,int>> pack(p);
    for(int i=0; i<p; ++i){
        int d,pp;
        cin>>d>>pp;
        pack[i]={d,pp};
    }

    sort(pack.begin(), pack.end(), [&](auto a, auto &b) {
        return a.first<b.first || (a.first==b.first && a.second<b.second);
    });

    vector<int> pl;
    pl.reserve(p);
    for(auto &[a,b]:pack){
        pl.push_back(b);
    }

    SegTree seg(p);
    seg.build(0,0,p-1,pl);
    
    for(Edge &x:edges){
        int dist=x.w;
        pair<int,int> find={dist,LLONG_MIN};
        int pos=lower_bound(pack.begin(), pack.end(), find)-pack.begin();
        x.w=(pos==p?LLONG_MAX:seg.query(0,0,p-1,pos,p-1));
    }

    sort(edges.begin(), edges.end(), [&](auto &a, auto &b) { return a.w<b.w; });

    int ans=0;
    for(Edge &x:edges) {
        int u=x.u;
        int v=x.v;
        if(dsu.find(u)!=dsu.find(v)){
            dsu.unite(u,v);
            ans+=x.w;
        }
    }
    cout<<ans;
    return 0;
}