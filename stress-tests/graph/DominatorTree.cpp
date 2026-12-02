#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/DominatorTree.h"

vi reach(vector<vi>& g, int s, int ban) {
	int n = sz(g); vi vis(n);
	if (s == ban) return vis;
	vi st{s}; vis[s] = 1;
	while (sz(st)) { int u = st.back(); st.pop_back();
		for (int v : g[u]) if (v != ban && !vis[v]) vis[v] = 1, st.push_back(v); }
	return vis;
}
int main() {
	rep(it, 0, 3000) {
		int n = rnd(1, it < 1500 ? 8 : 40), m = rnd(0, 3 * n), s = rnd(0, n - 1);
		vector<vi> g(n);
		if (rnd(0, 1)) rep(i, 1, n) g[rnd(0, i - 1)].push_back(i); // make most reachable
		rep(i, 0, m) g[rnd(0, n - 1)].push_back(rnd(0, n - 1));
		vi idom = dominators(g, s);
		vi R = reach(g, s, -1);
		vector<vi> dom(n, vi(n)); // dom[v][d]
		rep(d, 0, n) { vi r = reach(g, s, d); rep(v, 0, n) if (R[v] && !r[v]) dom[v][d] = 1; }
		rep(v, 0, n) {
			if (!R[v] || v == s) { assert(idom[v] == -1); continue; }
			int best = -1, bc = -1;
			rep(d, 0, n) if (d != v && dom[v][d]) {
				int c = accumulate(all(dom[d]), 0);
				if (c > bc) bc = c, best = d;
			}
			assert(idom[v] == best);
		}
	}
	// speed / big
	int n = 200000; vector<vi> g(n);
	rep(i, 1, n) g[i - 1].push_back(i);
	rep(i, 0, 400000) g[rnd(0, n - 1)].push_back(rnd(0, n - 1));
	auto t = clock(); vi d = dominators(g, 0);
	printf("big: %.3fs\n", (double)(clock() - t) / CLOCKS_PER_SEC);
	puts("Dominator OK");
}
