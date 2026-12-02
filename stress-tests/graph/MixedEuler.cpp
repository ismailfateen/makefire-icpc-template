#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/MixedEuler.h"
#include "../../content/graph/EulerWalk.h"

int main() {
	int yes = 0;
	rep(it,0,30000) {
		int n = (int)rnd(1, 6), m = (int)rnd(0, 10);
		vector<array<int, 3>> E;
		vi und;
		rep(i,0,m) {
			E.push_back({(int)rnd(0, n - 1), (int)rnd(0, n - 1), (int)rnd(0, 1)});
			if (!E[i][2]) und.push_back(i);
		}
		bool can = 0;
		rep(mask,0,1 << sz(und)) {
			vi d(n);
			vector<char> flip(m);
			rep(k,0,sz(und)) if (mask >> k & 1) flip[und[k]] = 1;
			rep(i,0,m) {
				int u = E[i][0], v = E[i][1];
				if (flip[i]) swap(u, v);
				d[u]++, d[v]--;
			}
			if (count(all(d), 0) == n) { can = 1; break; }
		}
		auto o = mixedEuler(n, E);
		assert(can == (sz(o) == m || m == 0));
		if (!can || m == 0) continue;
		yes++;
		vi d(n);
		rep(i,0,m) {
			auto [u, v] = o[i];
			if (E[i][2]) assert(u == E[i][0] && v == E[i][1]);
			else assert((u == E[i][0] && v == E[i][1]) || (u == E[i][1] && v == E[i][0]));
			d[u]++, d[v]--;
		}
		rep(i,0,n) assert(d[i] == 0);
		vector<vector<pii>> g(n);
		rep(i,0,m) g[o[i].first].push_back({o[i].second, i});
		// connected (as undirected) => euler circuit exists
		vi p(n); iota(all(p), 0);
		function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
		for (auto e : E) p[f(e[0])] = f(e[1]);
		set<int> roots;
		for (auto e : E) roots.insert(f(e[0]));
		vi cyc = eulerWalk(g, m, E[0][0]);
		assert((sz(roots) == 1) == !cyc.empty());
		if (!cyc.empty()) assert(cyc.front() == cyc.back());
	}
	{
		int n = 100000, m = 400000;
		vector<array<int, 3>> E;
		// build an Euler circuit, then hide orientation of half the edges
		vi walk = {0};
		rep(i,0,m - 1) walk.push_back((int)rnd(0, n - 1));
		walk.push_back(0);
		rep(i,0,m) E.push_back({walk[i], walk[i + 1], (int)rnd(0, 1)});
		rep(i,0,m) if (!E[i][2] && rnd(0, 1)) swap(E[i][0], E[i][1]);
		auto o = mixedEuler(n, E);
		assert(sz(o) == m);
	}
	cout << "OK " << yes << endl;
}
