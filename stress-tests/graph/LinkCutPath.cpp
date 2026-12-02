#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/LinkCutPath.h"

int n; vector<set<int>> adj; vector<ll> val;
vi pathOf(int u, int v) { // vertices on u-v path, empty if disconnected
	vi par(n, -2); par[u] = -1; vi q{u};
	rep(i,0,sz(q)) for (int w : adj[q[i]]) if (par[w] == -2) par[w] = q[i], q.push_back(w);
	if (par[v] == -2) return {};
	vi r;
	for (int x = v; x != -1; x = par[x]) r.push_back(x);
	return r;
}

int main() {
	rep(it,0,3000) {
		n = (int)rnd(1, 10);
		adj.assign(n, {}); val.assign(n, 0);
		LinkCutPath t(n);
		vector<pii> edges;
		rep(op,0,300) {
			int k = (int)rnd(0, 6), u = (int)rnd(0, n - 1), v = (int)rnd(0, n - 1);
			vi p = pathOf(u, v);
			if (k == 0) {
				assert(t.conn(u, v) == !p.empty());
				if (p.empty()) t.link(u, v), adj[u].insert(v), adj[v].insert(u), edges.push_back({u, v});
			} else if (k == 1 && sz(edges)) {
				int i = (int)rnd(0, sz(edges) - 1);
				auto [a, b] = edges[i];
				if (rnd(0, 1)) swap(a, b);
				t.cut(a, b); adj[a].erase(b), adj[b].erase(a);
				edges.erase(edges.begin() + i);
			} else if (k == 2) {
				ll x = rnd(-100, 100); t.set(u, x), val[u] = x;
			} else if (k == 3 && sz(p)) {
				ll x = rnd(-100, 100); t.add(u, v, x);
				for (int w : p) val[w] += x;
			} else if (k == 4 && sz(p)) {
				ll s = 0, mx = LLONG_MIN;
				for (int w : p) s += val[w], mx = max(mx, val[w]);
				auto r = t.query(u, v);
				assert(r[0] == s && r[1] == mx);
			} else if (k == 5 && sz(p)) {
				int r = (int)rnd(0, n - 1);
				if (pathOf(r, u).empty()) continue;
				vi pu = pathOf(r, u), pv = pathOf(r, v); // end at r
				reverse(all(pu)), reverse(all(pv));
				int l = 0;
				while (l + 1 < sz(pu) && l + 1 < sz(pv) && pu[l + 1] == pv[l + 1]) l++;
				assert(t.lca(r, u, v) == pu[l]);
			} else if (k == 6) {
				assert(t.conn(u, v) == !p.empty());
			}
		}
	}
	// speed: random tree on 2e5 vertices, path ops
	int N = 200000; LinkCutPath t(N);
	rep(i,1,N) t.link(i, (int)rnd(max(0, i - 3), i - 1));
	ll h = 0;
	rep(q,0,300000) {
		int u = (int)rnd(0, N - 1), v = (int)rnd(0, N - 1);
		if (q % 2) t.add(u, v, rnd(-5, 5)); else h += t.query(u, v)[0];
	}
	cout << h % 2 << " OK" << endl;
}
