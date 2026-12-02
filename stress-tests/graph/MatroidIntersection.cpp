#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/MatroidIntersection.h"

bool forest(int V, vector<pii>& e, int mask) {
	vi p(V); iota(all(p), 0);
	function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
	rep(i,0,sz(e)) if (mask >> i & 1) {
		int a = f(e[i].first), b = f(e[i].second);
		if (a == b) return 0;
		p[a] = b;
	}
	return 1;
}
bool colorOk(vi& col, vi& cap, int mask) {
	vi c(sz(cap));
	rep(i,0,sz(col)) if (mask >> i & 1) if (++c[col[i]] > cap[col[i]]) return 0;
	return 1;
}

int main() {
	rep(it,0,6000) {
		int V = (int)rnd(1, 5), n = (int)rnd(0, 11), C = (int)rnd(1, 4), type = it % 3;
		vector<pii> e, e2;
		rep(i,0,n) e.push_back({(int)rnd(0, V - 1), (int)rnd(0, V - 1)});
		rep(i,0,n) e2.push_back({(int)rnd(0, V - 1), (int)rnd(0, V - 1)});
		vi col(n), cap(C), col2(n), cap2(C);
		rep(i,0,n) col[i] = (int)rnd(0, C - 1), col2[i] = (int)rnd(0, C - 1);
		rep(i,0,C) cap[i] = (int)rnd(0, 2), cap2[i] = (int)rnd(0, 2);
		auto ind = [&](int mask) {
			if (type == 0) return forest(V, e, mask) && colorOk(col, cap, mask);
			if (type == 1) return forest(V, e, mask) && forest(V, e2, mask);
			return colorOk(col, cap, mask) && colorOk(col2, cap2, mask);
		};
		int best = 0;
		rep(mask,0,1 << n) if (ind(mask)) best = max(best, __builtin_popcount(mask));
		vector<bool> in;
		Graphic g1(V, e), g2(V, e2);
		Colorful c1{col, cap}, c2{col2, cap2};
		if (type == 0) in = matroidInter(n, g1, c1);
		else if (type == 1) in = matroidInter(n, g1, g2);
		else in = matroidInter(n, c1, c2);
		int mask = 0;
		rep(i,0,n) if (in[i]) mask |= 1 << i;
		assert(ind(mask) && __builtin_popcount(mask) == best);
	}
	{
		// colorful spanning tree, speed
		int V = 300, n = 3000, C = 400;
		vector<pii> e; vi col(n), cap(C, 1);
		rep(i,0,n) e.push_back({(int)rnd(0, V - 1), (int)rnd(0, V - 1)}), col[i] = (int)rnd(0, C - 1);
		Graphic g(V, e); Colorful c{col, cap};
		auto in = matroidInter(n, g, c);
		cout << count(all(in), true) << endl;
	}
	cout << "OK" << endl;
}
