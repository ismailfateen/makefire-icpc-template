#include "../utilities/template.h"

#include "../../content/graph/PathMax.h"
// min / sum variants, generated from PathMax.h by sed (see the
// header Description): ID -> LLONG_MAX / 0, max -> min / a + b
#ifdef VARIANTS
namespace vmin {
#include "/tmp/mf/PathMin.h"
}
namespace vsum {
#include "/tmp/mf/PathSum.h"
}
#endif

mt19937 rng(11);
typedef vector<vector<pair<int, ll>>> G;

// brute: parent pointers via DFS, then walk up
struct Brute {
	vi par, dep; vector<ll> w;
	Brute(G& g, int r) : par(sz(g), -1), dep(sz(g)), w(sz(g)) {
		vi st{r}; par[r] = r;
		while (sz(st)) {
			int u = st.back(); st.pop_back();
			for (auto [v, c] : g[u]) if (par[v] < 0)
				par[v] = u, dep[v] = dep[u] + 1, w[v] = c, st.push_back(v);
		}
	}
	array<ll, 4> q(int u, int v) { // lca, max, min, sum
		ll mx = LLONG_MIN, mn = LLONG_MAX, s = 0;
		while (u != v) {
			if (dep[u] < dep[v]) swap(u, v);
			mx = max(mx, w[u]), mn = min(mn, w[u]), s += w[u];
			u = par[u];
		}
		return {u, mx, mn, s};
	}
};

G randTree(int n, ll W) {
	G g(n);
	vi perm(n); iota(all(perm), 0); shuffle(all(perm), rng);
	rep(i,1,n) {
		int p = rng() % 3 ? rng() % i : i - 1; // mix of deep / bushy
		ll c = (ll)(rng() % (2 * W + 1)) - W;
		g[perm[i]].push_back({perm[p], c});
		g[perm[p]].push_back({perm[i], c});
	}
	return g;
}

struct DSU { vi p; DSU(int n) : p(n, -1) {}
	int f(int x) { return p[x] < 0 ? x : p[x] = f(p[x]); }
	bool j(int a, int b) { a = f(a), b = f(b); if (a == b) return 0; p[a] = b; return 1; } };

int main() {
	rep(it,0,20000) {
		int n = rng() % 60 + 1, r = rng() % n;
		ll W = it % 3 == 0 ? 2 : 1000000000;
		G g = randTree(n, W);
		PathMax pm(g, r);
#ifdef VARIANTS
		vmin::PathMax pn(g, r); vsum::PathMax ps(g, r);
#endif
		Brute b(g, r);
		rep(qq,0,50) {
			int u = rng() % n, v = rng() % n;
			auto e = b.q(u, v);
			auto [l, mx] = pm.query(u, v);
			assert(l == e[0] && mx == e[1]);
			assert(pm.d[u] == b.dep[u]);
#ifdef VARIANTS
			assert(pn.query(u, v) == make_pair((int)e[0], e[2]));
			assert(ps.query(u, v) == make_pair((int)e[0], e[3]));
#endif
		}
	}
	puts("path queries ok");
	// MST claim: edge in some MST iff w == pathmax in one MST
	rep(it,0,3000) {
		int n = rng() % 5 + 2, m = rng() % 6 + n - 1;
		vector<array<int, 3>> E(m); // w, u, v
		for (auto& [w, u, v] : E) u = rng() % n, v = rng() % n, w = rng() % 4;
		rep(i,1,n) E[i - 1] = {(int)(rng() % 4), (int)(rng() % i), i};
		// all spanning trees by subset enumeration
		ll best = LLONG_MAX; vector<ll> costs; vi inSome(m);
		vector<pair<int, ll>> trees;
		rep(mask,0,1 << m) if (__builtin_popcount(mask) == n - 1) {
			DSU d(n); bool ok = 1; ll c = 0;
			rep(i,0,m) if (mask >> i & 1) ok &= d.j(E[i][1], E[i][2]), c += E[i][0];
			if (ok) trees.push_back({mask, c}), best = min(best, c);
		}
		for (auto [mask, c] : trees) if (c == best)
			rep(i,0,m) if (mask >> i & 1) inSome[i] = 1;
		// Kruskal
		vi ord(m); iota(all(ord), 0);
		sort(all(ord), [&](int a, int b) { return E[a][0] < E[b][0]; });
		DSU d(n); vi inT(m); G g(n); ll T = 0;
		for (int i : ord) if (d.j(E[i][1], E[i][2])) {
			inT[i] = 1, T += E[i][0];
			g[E[i][1]].push_back({E[i][2], E[i][0]});
			g[E[i][2]].push_back({E[i][1], E[i][0]});
		}
		assert(T == best);
		PathMax pm(g);
		ll bf2 = LLONG_MAX;
		rep(i,0,m) {
			bool claim = inT[i] || E[i][0] == pm.query(E[i][1], E[i][2]).second;
			assert(claim == (bool)inSome[i]);
		}
		// non-strict second best: best tree != Kruskal's tree
		int kmask = 0; rep(i,0,m) if (inT[i]) kmask |= 1 << i;
		for (auto [mask, c] : trees) if (mask != kmask) bf2 = min(bf2, c);
		// self-loop edges are never in a tree; ignore them in both
		ll s2 = LLONG_MAX;
		rep(i,0,m) if (!inT[i] && E[i][1] != E[i][2])
			s2 = min(s2, T + E[i][0] - pm.query(E[i][1], E[i][2]).second);
		assert(s2 == bf2);
	}
	puts("MST claims ok");
	int n = 200000;
	G g = randTree(n, 1000000000);
	vector<pii> Q(n);
	for (auto& [u, v] : Q) u = rng() % n, v = rng() % n;
	auto t = clock();
	PathMax pm(g);
	ll h = 0;
	for (auto [u, v] : Q) h ^= pm.query(u, v).second;
	printf("n=q=2e5: %.3fs (%lld)\n", double(clock() - t) / CLOCKS_PER_SEC, h);
	// path graph (max depth)
	G p(n);
	rep(i,1,n) p[i].push_back({i - 1, i}), p[i - 1].push_back({i, i});
	t = clock();
	PathMax pp(p);
	rep(i,0,n) assert(pp.query(0, i).second == (i ? i : LLONG_MIN));
	printf("path 2e5: %.3fs\n", double(clock() - t) / CLOCKS_PER_SEC);
	puts("Tests passed");
}
