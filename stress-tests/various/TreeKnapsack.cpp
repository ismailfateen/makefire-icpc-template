#include "../utilities/template.h"
mt19937_64 rng(9);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/TreeKnapsack.h"

vector<vi> mkTree(int n, int type) {
	vector<vi> g(n);
	vi perm(n); iota(all(perm), 0);
	shuffle(perm.begin() + 1, perm.end(), rng); // 0 = build root
	if (type == 3) shuffle(all(perm), rng); // 0 anywhere
	rep(i,1,n) {
		int p;
		if (type == 0) p = (int)rnd(0, i - 1);      // random
		else if (type == 1) p = i - 1;              // path
		else if (type == 2) p = 0;                  // star
		else if (type == 4) p = i < n / 2 ? i - 1 : (int)rnd(0, n / 2 - 1);
		else p = (int)rnd(max(0, i - 3), i - 1);    // long-ish
		g[perm[i]].push_back(perm[p]), g[perm[p]].push_back(perm[i]);
	}
	return g;
}

int main(int argc, char** argv) {
	bool quick = argc > 1;
	const ll NEG = LLONG_MIN / 4;
	rep(it,0,30000) {
		int n = (int)rnd(1, 12), K = (int)rnd(1, 14);
		if (it % 10 == 0) K = 1;
		auto g = mkTree(n, it % 6);
		vector<ll> w(n);
		for (ll& x : w) x = rnd(-20, 20);
		if (it % 5 == 0) for (ll& x : w) x = rnd(0, 1e12);
		vector<ll> best, r = treeKnap(g, w, K, best);
		int L = min(n, K);
		assert(sz(r) == L + 1 && sz(best) == L + 1);
		vector<ll> er(L + 1, NEG), eb(L + 1, NEG);
		er[0] = eb[0] = 0;
		rep(m,1,1 << n) {
			int c = __builtin_popcount(m);
			if (c > L) continue;
			// connected? BFS inside m from lowest set vertex
			int s = __builtin_ctz(m), seen = 1 << s; vi q{s};
			rep(i,0,sz(q)) for (int v : g[q[i]])
				if ((m >> v & 1) && !(seen >> v & 1))
					seen |= 1 << v, q.push_back(v);
			if (seen != m) continue;
			ll tot = 0; rep(v,0,n) if (m >> v & 1) tot += w[v];
			eb[c] = max(eb[c], tot);
			if (m & 1) er[c] = max(er[c], tot);
		}
		assert(r == er && best == eb);
	}
	// independent: all weights 1 -> r[j] = j; path with root at end
	{ int n = 300; auto g = mkTree(n, 1); vector<ll> w(n, 1), b;
		auto r = treeKnap(g, w, 50, b);
		rep(j,0,51) assert(r[j] == j && b[j] == j); }
	if (!quick) rep(type,0,5) {
		int n = 5000, K = 5000;
		auto g = mkTree(n, type);
		vector<ll> w(n), best;
		for (ll& x : w) x = rnd(-1e9, 1e9);
		auto t0 = chrono::steady_clock::now();
		auto r = treeKnap(g, w, K, best);
		double t = chrono::duration<double>(
			chrono::steady_clock::now() - t0).count();
		ll tot = 0; for (ll x : w) tot += x;
		assert(r[n] == tot && best[n] == tot);
		printf("n=K=5000 type %d: %.3fs\n", type, t);
	}
	if (!quick) { // small K, big n
		int n = 200000, K = 50;
		auto g = mkTree(n, 0);
		vector<ll> w(n, 1), best;
		auto t0 = chrono::steady_clock::now();
		auto r = treeKnap(g, w, K, best);
		double t = chrono::duration<double>(
			chrono::steady_clock::now() - t0).count();
		assert(r[K] == K);
		printf("n=2e5 K=50: %.3fs\n", t);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
