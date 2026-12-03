#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/SteinerTree.h"

const ll BINF = LLONG_MAX / 4;
struct E { int a, b; ll w; };

int findp(vi& p, int x) { return p[x] == x ? x : p[x] = findp(p, p[x]); }

// brute 1: enumerate all edge subsets
ll brute1(int n, vector<E>& ed, vi& T) {
	int m = sz(ed); ll best = BINF;
	rep(mask, 0, 1 << m) {
		vi p(n); iota(all(p), 0); ll w = 0;
		rep(i, 0, m) if (mask >> i & 1) {
			w += ed[i].w;
			p[findp(p, ed[i].a)] = findp(p, ed[i].b);
		}
		bool ok = 1;
		for (int t : T) if (findp(p, t) != findp(p, T[0])) ok = 0;
		if (ok) best = min(best, w);
	}
	return T.empty() ? 0 : best;
}

// brute 2: vertex subsets containing T, MST of induced subgraph
ll brute2(int n, vector<E>& ed, vi& T) {
	if (T.empty()) return 0;
	int need = 0;
	for (int t : T) need |= 1 << t;
	vector<E> s = ed;
	sort(all(s), [](E x, E y) { return x.w < y.w; });
	ll best = BINF;
	rep(V, 0, 1 << n) if ((V & need) == need) {
		vi p(n); iota(all(p), 0); ll w = 0;
		for (E e : s) if ((V >> e.a & 1) && (V >> e.b & 1)) {
			int x = findp(p, e.a), y = findp(p, e.b);
			if (x != y) p[x] = y, w += e.w;
		}
		bool ok = 1; int r = -1;
		rep(v, 0, n) if (V >> v & 1) {
			if (r < 0) r = findp(p, v);
			else if (findp(p, v) != r) ok = 0;
		}
		if (ok) best = min(best, w);
	}
	return best;
}

int main() {
	srand(777);
	rep(it, 0, 20000) {
		int n = randIncl(1, 7);
		int m = randIncl(0, 11);
		int W = randIncl(0, 5);
		vector<E> ed;
		vector<vector<pair<int,ll>>> g(n);
		rep(i, 0, m) {
			E e{randRange(n), randRange(n), (ll)randIncl(0, W)};
			ed.push_back(e);
			g[e.a].push_back({e.b, e.w}), g[e.b].push_back({e.a, e.w});
		}
		int k = randIncl(0, 5);
		vi T;
		rep(i, 0, k) T.push_back(randRange(n)); // may repeat
		ll r = steiner(g, T), b1 = brute1(n, ed, T), b2 = brute2(n, ed, T);
		if (sz(T) <= 1) assert(r == 0);
		if (r != b1 || b1 != b2) {
			cout << "FAIL n=" << n << " " << r << " " << b1 << " " << b2 << endl;
			return 1;
		}
	}
	cout << "brute ok" << endl;
	// timing: k=10, n=1e4, m=5e4 (connected)
	{
		int n = 10000, m = 50000;
		vector<vector<pair<int,ll>>> g(n);
		auto add = [&](int a, int b, ll w) { g[a].push_back({b, w}), g[b].push_back({a, w}); };
		rep(i, 1, n) add(i, randRange(i), randIncl(1, 1000000));
		rep(i, n - 1, m) add(randRange(n), randRange(n), randIncl(1, 1000000));
		vi T;
		rep(i, 0, 10) T.push_back(randRange(n));
		auto t0 = clock();
		ll r = steiner(g, T);
		cout << "k=10 n=1e4 m=5e4: " << r << " time "
			<< (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
