#include <bits/stdc++.h>
#pragma GCC optimize("O3") // With a little bit cheat

#define int long long int

using namespace std;

struct Point {
    int x,y;

    void input() {
        cin>>x>>y;
    }

	// double is too slow
    __int128 operator-(const Point &other) const {
    	__int128 dx=(__int128)x-other.x;
    	__int128 dy=(__int128)y-other.y;
    	return dx*dx+dy*dy;
    }

    bool operator<(Point &other) {
        if (x==other.x) return y<other.y;
        return x<other.x;
    }
};

const pair<Point, Point> INF{{-10000000,-10000000}, {10000000,10000000}};

pair<Point,Point> get(pair<Point,Point> a, pair<Point,Point> b) {
    return (a.first-a.second < b.first-b.second ? a:b);
}

pair<Point,Point> strip_solve(vector<Point> &strip) {
    int n=strip.size();
    pair<Point,Point> res=INF;
    for(int i=0; i<n; ++i){
        for(int j=i+1; j<n && j-i<9; j++) {
            pair<Point,Point> pp=make_pair(strip[i],strip[j]);
			res=get(res,pp);
		}
    }
    return res;
}

pair<Point,Point> find_closest(int l, int r, vector<Point> &points, bool &works, int rad, int d){
    if(!works) return INF;
    if(l==r) return INF;
    int mid=l+(r-l)/2;
    
    pair<Point,Point> ans_left=find_closest(l,mid,points,works,rad,d);
    pair<Point,Point> ans_right=find_closest(mid+1,r,points,works,rad,d);
    pair<Point,Point> ans=get(ans_left,ans_right);

    __int128 delta=ans.first-ans.second;
    Point midpoint=points[mid];
    vector<Point> strip;
    for(int i=l; i<=r; ++i){
	__int128 dx=(__int128)midpoint.x-points[i].x;
        if(dx*dx<delta) {
            strip.push_back(points[i]);
        }
    }
    sort(strip.begin(), strip.end(), [&](auto &a, auto &b) {
        return a.y<b.y || (a.y==b.y && a.x<b.x);
    });
    pair<Point,Point> fp=get(ans, strip_solve(strip));
    __int128 lim=2*(__int128)rad+d;
    if(lim>0 && fp.first-fp.second<lim*lim){
        works=false;
        return INF;
    }
    else return fp;
}

void solve() {
    int n,r,d;
    cin>>n>>r>>d;

    vector<Point> points(n);
    for(int i=0; i<n; ++i){
        points[i].input();
    }
    sort(points.begin(), points.end());
    
    bool works=true;
    pair<Point,Point> closest=find_closest(0,n-1,points,works,r,d);
    cout<<(works?"Y":"N")<<'\n';
}

int32_t main() {
    cin.tie(nullptr)->ios_base::sync_with_stdio(false);
    int t; cin>>t;
    while(t--) solve();
    return 0;
}
