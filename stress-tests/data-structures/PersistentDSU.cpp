#include "../utilities/template.h"
mt19937_64 rng(23);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/PersistentDSU.h"

// brute: component label array per version
vi unite(vi c, int a, int b) {
	int x = c[a], y = c[b];
	for (int& z : c) if (z == y) z = x;
	return c;
}

int main() {
	rep(it,0,3000) {
		int n = (int)rnd(1, it % 10 == 0 ? 2 : 10), ops = (int)rnd(0, 60);
		PDSU d(n);
		vector<vi> B{vi(n)};
		iota(all(B[0]), 0);
		rep(o,0,ops) {
			int v = (int)rnd(0, sz(B) - 1);
			if (it % 3 == 0) v = sz(B) - 1; // linear history
			int a = (int)rnd(0, n - 1), b = (int)rnd(0, n - 1);
			int nv = d.join(v, a, b);
			B.push_back(unite(B[v], a, b));
			assert(nv == sz(B) - 1);
			rep(k,0,3) { // check a few random versions completely
				int w = (int)rnd(0, sz(B) - 1);
				rep(x,0,n) {
					int f = d.find(w, x);
					assert(0 <= f && f < n && d.find(w, f) == f && B[w][f] == B[w][x]);
					rep(y,0,n) assert((d.find(w, x) == d.find(w, y)) == (B[w][x] == B[w][y]));
				}
			}
		}
		rep(w,0,sz(B)) rep(x,0,n) rep(y,0,n) // final full check of every version
			assert((d.find(w, x) == d.find(w, y)) == (B[w][x] == B[w][y]));
	}
#ifndef SAN
	int n = 200000, q = 200000;
	auto t0 = clock();
	PDSU d(n);
	ll h = 0;
	rep(i,0,q) {
		int v = (int)(rng() % (i + 1));
		if (i % 2) v = i; // half extend the newest version, half branch
		d.join(v, (int)(rng() % n), (int)(rng() % n));
		h += d.find((int)(rng() % (i + 2)), (int)(rng() % n));
	}
	// worst-ish: one long chain of unions in a single history
	PDSU e(n);
	rep(i,1,n) e.join(i - 1, i - 1, i);
	rep(i,0,q) h += e.find(n - 1, (int)(rng() % n));
	fprintf(stderr, "n=2e5: 2x(2e5 joins + 2e5 finds): %.3fs, nodes %d (%lld)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, sz(d.ch) + sz(e.ch), h);
	rep(x,0,n) assert(e.find(n - 1, x) == e.find(n - 1, 0));
#endif
	cout << "Tests passed!" << endl;
}
