#include "../utilities/template.h"
mt19937_64 rng(7);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/SparseTable2D.h"

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(1, it % 5 == 0 ? 2 : 13);
		int m = (int)rnd(1, it % 7 == 0 ? 2 : 13);
		if (it % 11 == 0) n = 1;
		if (it % 13 == 0) m = 1;
		ll V = it % 3 == 0 ? 0 : it % 3 == 1 ? 3 : (ll)1e18;
		vector<vector<ll>> g(n, vector<ll>(m)), ng = g;
		rep(i,0,n) rep(j,0,m) g[i][j] = rnd(-V, V), ng[i][j] = -g[i][j];
		RMQ2D<ll> t(g), tn(ng); // tn gives max via -min(-x)
		rep(r1,0,n) rep(r2,r1+1,n+1) rep(c1,0,m) rep(c2,c1+1,m+1) {
			if (n * m > 40 && rnd(0, 3)) continue;
			ll mn = LLONG_MAX, mx = LLONG_MIN;
			rep(i,r1,r2) rep(j,c1,c2) mn = min(mn, g[i][j]), mx = max(mx, g[i][j]);
			assert(t.query(r1, c1, r2, c2) == mn);
			assert(-tn.query(r1, c1, r2, c2) == mx);
		}
	}
	{ RMQ2D<int> e(vector<vi>{}); RMQ2D<int> e2(vector<vi>(3)); } // empty grids construct
#ifndef SAN
	int n = 500, m = 500;
	vector<vi> g(n, vi(m));
	for (auto& r : g) for (int& x : r) x = (int)rnd(0, 1e9);
	auto t0 = clock();
	RMQ2D<int> t(g);
	ll h = 0;
	rep(q,0,10000000) {
		int r1 = (int)(rng() % n), r2 = (int)(rng() % n), c1 = (int)(rng() % m), c2 = (int)(rng() % m);
		if (r1 > r2) swap(r1, r2);
		if (c1 > c2) swap(c1, c2);
		h += t.query(r1, c1, r2 + 1, c2 + 1);
	}
	fprintf(stderr, "500x500 build + 1e7 queries: %.3fs (%lld)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, h);
	// spot-check the big one against brute
	rep(q,0,200) {
		int r1 = (int)(rng() % n), r2 = (int)(rng() % n), c1 = (int)(rng() % m), c2 = (int)(rng() % m);
		if (r1 > r2) swap(r1, r2);
		if (c1 > c2) swap(c1, c2);
		int mn = INT_MAX;
		rep(i,r1,r2+1) rep(j,c1,c2+1) mn = min(mn, g[i][j]);
		assert(t.query(r1, c1, r2 + 1, c2 + 1) == mn);
	}
#endif
	cout << "Tests passed!" << endl;
}
