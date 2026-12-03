#include "../utilities/template.h"
mt19937_64 rng(11);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/RangeFenwick.h"

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(0, it % 5 == 0 ? 1 : 40);
		ll X = it % 2 ? 5 : 1000000000;
		RangeFT f(n); vector<ll> b(n);
		rep(o,0,60) {
			int l = (int)rnd(0, n), r = (int)rnd(0, n);
			if (l > r) swap(l, r);
			if (rnd(0, 6) == 0) r = l;
			if (rnd(0, 1)) {
				ll x = rnd(-X, X);
				f.add(l, r, x);
				rep(i,l,r) b[i] += x;
			} else {
				ll s = 0; rep(i,l,r) s += b[i];
				assert(f.sum(l, r) == s);
				ll p = 0; rep(i,0,l) p += b[i];
				assert(f.pre(l) == p);
			}
		}
		ll s = 0; rep(i,0,n) s += b[i];
		assert(f.sum(0, n) == s && f.pre(n) == s);
	}
	// independent check vs difference-array recomputation, n = 2000
	{
		int n = 2000; RangeFT f(n); vector<ll> d(n + 1);
		rep(o,0,20000) {
			int l = (int)rnd(0, n), r = (int)rnd(l, n); ll x = rnd(-1e6, 1e6);
			f.add(l, r, x), d[l] += x, d[r] -= x;
			if (o % 1000 == 0) {
				ll cur = 0, pre = 0;
				rep(i,0,n) { cur += d[i]; pre += cur; assert(f.pre(i + 1) == pre); }
			}
		}
	}
	int n = 1000000; RangeFT f(n);
	vector<array<int, 3>> ops(1000000);
	for (auto& [t, l, r] : ops) {
		t = (int)rnd(0, 1), l = (int)rnd(0, n), r = (int)rnd(0, n);
		if (l > r) swap(l, r);
	}
	auto t0 = clock(); ll h = 0;
	for (auto [t, l, r] : ops) {
		if (t) f.add(l, r, l ^ r);
		else h ^= f.sum(l, r);
	}
	fprintf(stderr, "1e6 ops n=1e6: %.2fs (%lld)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, h);
	cout << "Tests passed!" << endl;
}
