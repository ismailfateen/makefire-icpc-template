#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/EulerTourTree.h"

int n; vector<set<int>> adj; vector<ll> w;
ll dfs(int u, int p, vi& seen) {
	seen[u] = 1; ll s = w[u];
	for (int v : adj[u]) if (v != p) s += dfs(v, u, seen);
	return s;
}

int main() {
	rep(it,0,3000) {
		n = (int)rnd(1, 10);
		adj.assign(n, {}); w.assign(n, 1);
		ETT t(n); vector<pii> edges;
		rep(op,0,300) {
			int k = (int)rnd(0, 5), u = (int)rnd(0, n - 1), v = (int)rnd(0, n - 1);
			vi seen(n);
			ll cs = dfs(u, -1, seen);
			bool c = seen[v];
			if (k == 0) {
				assert(t.conn(u, v) == c);
				if (!c) t.link(u, v), adj[u].insert(v), adj[v].insert(u), edges.push_back({u, v});
			} else if (k == 1 && sz(edges)) {
				int i = (int)rnd(0, sz(edges) - 1);
				auto [a, b] = edges[i];
				if (rnd(0, 1)) swap(a, b);
				t.cut(a, b); adj[a].erase(b), adj[b].erase(a);
				edges.erase(edges.begin() + i);
			} else if (k == 2) {
				ll x = rnd(-100, 100); t.setW(u, x), w[u] = x;
			} else if (k == 3) {
				assert(t.comp(u) == cs);
			} else if (k == 4 && sz(edges)) {
				auto [a, b] = edges[rnd(0, sz(edges) - 1)];
				if (rnd(0, 1)) swap(a, b);
				vi s2(n);
				assert(t.sub(a, b) == dfs(a, b, s2));
			} else if (k == 5) {
				assert(t.conn(u, v) == c);
			}
		}
	}
	int N = 200000; ETT t(N); vector<pii> es;
	rep(i,1,N) { int p = (int)rnd(0, i - 1); t.link(i, p); es.push_back({i, p}); }
	ll h = 0;
	rep(q,0,200000) {
		int i = (int)rnd(0, sz(es) - 1);
		auto [a, b] = es[i];
		h += t.sub(a, b);
		t.cut(a, b);
		int c = (int)rnd(0, N - 1);
		if (t.conn(a, c)) c = b;
		t.link(a, c); es[i] = {a, c};
	}
	cout << h % 2 << " OK" << endl;
}
