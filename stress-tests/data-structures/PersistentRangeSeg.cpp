#include "../utilities/template.h"

#include "../../content/data-structures/PersistentRangeSeg.h"
#include "../../content/data-structures/DynamicSegTree.h"

mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

int main() {
	// brute force over all versions, branching from random old versions
	rep(it, 0, 3000) {
		ll lo = rnd(-8, 3), hi = lo + rnd(1, 12);
		PRSeg t(lo, hi);
		vector<int> root{0};
		vector<vector<ll>> arr{vector<ll>(hi - lo, 0)};
		int ops = (int)rnd(1, 40);
		rep(o, 0, ops) {
			int ver = (int)rnd(0, sz(root) - 1);
			ll a = rnd(lo - 3, hi + 3), b = rnd(lo - 3, hi + 3), v = rnd(-5, 5);
			if (rnd(0, 4) == 0) b = a + rnd(0, 2);
			if (rnd(0, 9) == 0) a = lo, b = hi;
			root.push_back(t.add(root[ver], a, b, v));
			auto nw = arr[ver];
			for (ll x = max(a, lo); x < min(b, hi); x++) nw[x - lo] += v;
			arr.push_back(nw);
			rep(q, 0, 4) {
				int w = (int)rnd(0, sz(root) - 1);
				ll qa = rnd(lo - 3, hi + 3), qb = rnd(lo - 3, hi + 3);
				ll want = 0;
				for (ll x = max(qa, lo); x < min(qb, hi); x++) want += arr[w][x - lo];
				assert(t.query(root[w], qa, qb) == want);
			}
		}
		rep(w, 0, sz(root)) { // every version, every range
			for (ll a = lo - 1; a <= hi; a++) for (ll b = a; b <= hi + 1; b++) {
				ll want = 0;
				for (ll x = max(a, lo); x < min(b, hi); x++) want += arr[w][x - lo];
				assert(t.query(root[w], a, b) == want);
			}
		}
	}
	// independent check: newest version vs DynSeg on a huge range
	rep(it, 0, 50) {
		ll lo = -1000000000, hi = 1000000001;
		PRSeg t(lo, hi); DynSeg d(lo, hi); int r = 0;
		rep(o, 0, 2000) {
			ll a = rnd(lo, hi), b = rnd(lo, hi); if (a > b) swap(a, b);
			ll v = rnd(-1000, 1000);
			r = t.add(r, a, b, v); d.add(a, b, v);
			ll qa = rnd(lo, hi), qb = rnd(lo, hi); if (qa > qb) swap(qa, qb);
			assert(t.query(r, qa, qb) == d.query(qa, qb));
		}
	}
	// timing: 2e5 adds + 2e5 queries over [0, 1e9]
	{
		auto st = chrono::steady_clock::now();
		PRSeg t(0, 1000000001); t.reserve(200000 * 4 * 31);
		vector<int> root{0}; ll chk = 0;
		rep(o, 0, 200000) {
			ll a = rnd(0, 1000000000), b = rnd(0, 1000000000); if (a > b) swap(a, b);
			root.push_back(t.add(root[rnd(0, sz(root) - 1)], a, b + 1, rnd(-1e9, 1e9)));
			ll qa = rnd(0, 1000000000), qb = rnd(0, 1000000000); if (qa > qb) swap(qa, qb);
			chk ^= t.query(root[rnd(0, sz(root) - 1)], qa, qb + 1);
		}
		double sec = chrono::duration<double>(chrono::steady_clock::now() - st).count();
		cerr << "timing " << sec << "s nodes " << sz(t.s) << " chk " << chk << endl;
	}
	cout << "Tests passed!" << endl;
}
