#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/LazySegmentTree.h"
#include "../../content/graph/HLD.h"

const ll M = 1e9 + 7;
struct F { ll a, b; }; // x -> a x + b
F comp(F f, F g) { return {g.a * f.a % M, (g.a * f.b + g.b) % M}; } // f then g
ll ap(F f, ll x) { return (f.a * x + f.b) % M; }
// segment tree keeping both directions of composition
struct ST {
	int n; vector<F> fw, bw;
	ST(vector<F>& a) : n(sz(a)), fw(4 * n), bw(4 * n) { build(1, 0, n, a); }
	void build(int x, int l, int r, vector<F>& a) {
		if (r - l == 1) { fw[x] = bw[x] = a[l]; return; }
		int m = (l + r) / 2; build(2 * x, l, m, a), build(2 * x + 1, m, r, a);
		fw[x] = comp(fw[2 * x], fw[2 * x + 1]); bw[x] = comp(bw[2 * x + 1], bw[2 * x]);
	}
	F q(int x, int l, int r, int L, int R, bool rev) {
		if (R <= l || r <= L) return {1, 0};
		if (L <= l && r <= R) return rev ? bw[x] : fw[x];
		int m = (l + r) / 2;
		F a = q(2 * x, l, m, L, R, rev), b = q(2 * x + 1, m, r, L, R, rev);
		return rev ? comp(b, a) : comp(a, b);
	}
	F query(int l, int r, bool rev) { return q(1, 0, n, l, r + 1, rev); }
};

int main() {
	int segsMax = 0;
	rep(it, 0, 3000) {
		int n = rnd(1, it < 1000 ? 12 : 80), root = rnd(0, n - 1);
		vector<vi> g(n);
		int mode = rnd(0, 2);
		rep(i, 1, n) {
			int p = mode == 0 ? rnd(0, i - 1) : mode == 1 ? i - 1 : rnd(max(0, i - 3), i - 1);
			g[i].push_back(p), g[p].push_back(i);
		}
		rep(i, 0, n) shuffle(all(g[i]), rng);
		HLD h(g, root);
		vi par(n, -1), dep(n), seen(n);
		{ vi st{root}; seen[root] = 1; while (sz(st)) { int u = st.back(); st.pop_back();
			for (int v : g[u]) if (!seen[v]) seen[v] = 1, par[v] = u, dep[v] = dep[u] + 1, st.push_back(v); } }
		vi ord(n); rep(v, 0, n) ord[h.pos[v]] = v;
		{ vi s = h.pos; sort(all(s)); rep(i, 0, n) assert(s[i] == i); }
		auto isAnc = [&](int a, int w) { for (int x = w; x != -1; x = par[x]) if (x == a) return true; return false; };
		auto bpath = [&](int u, int v) {
			vi a, b;
			while (u != v) {
				if (dep[u] >= dep[v]) a.push_back(u), u = par[u];
				else b.push_back(v), v = par[v];
			}
			a.push_back(u); int l = u;
			a.insert(a.end(), b.rbegin(), b.rend());
			return make_pair(a, l);
		};
		rep(v, 0, n) {
			vi in(n); auto [l, r] = h.subtree(v);
			rep(i, l, r + 1) in[ord[i]] = 1;
			rep(w, 0, n) assert(in[w] == isAnc(v, w));
			auto [l2, r2] = h.subtree(v, 1); assert(l2 == l + 1 && r2 == r);
		}
		vector<F> raw(n);
		rep(i, 0, n) raw[i] = {rnd(0, M - 1), rnd(0, M - 1)};
		vector<F> val(n); rep(v, 0, n) val[v] = raw[h.pos[v]];
		ST st(raw);
		vi a(n), bv(n); rep(v, 0, n) bv[v] = rnd(-100, 100), a[h.pos[v]] = bv[v];
		Node* tr = new Node(a, 0, n);
		rep(q, 0, 30) {
			int u = rnd(0, n - 1), v = rnd(0, n - 1); bool e = rnd(0, 1);
			auto [bp, l] = bpath(u, v);
			assert(h.lca(u, v) == l);
			auto segs = h.path(u, v, e);
			segsMax = max(segsMax, sz(segs));
			vi got;
			for (auto [L, R, rev] : segs) {
				assert(L <= R);
				if (rev) for (int i = R; i >= L; i--) got.push_back(ord[i]);
				else rep(i, L, R + 1) got.push_back(ord[i]);
			}
			vi exp; for (int x : bp) if (!(e && x == l)) exp.push_back(x);
			assert(got == exp);
			F res{1, 0}, br{1, 0};
			for (auto [L, R, rev] : segs) res = comp(res, st.query(L, R, rev));
			for (int x : exp) br = comp(br, val[x]);
			ll x0 = rnd(0, M - 1);
			assert(ap(res, x0) == ap(br, x0));
			int op = rnd(0, 2);
			if (op == 0) {
				int d = rnd(-50, 50);
				for (auto [L, R, rev] : segs) tr->add(L, R + 1, d);
				for (int x : exp) bv[x] += d;
			} else if (op == 1) {
				int mx = -inf, bm = -inf;
				for (auto [L, R, rev] : segs) mx = max(mx, tr->query(L, R + 1));
				for (int x : exp) bm = max(bm, bv[x]);
				assert(mx == bm);
			} else {
				auto [L, R] = h.subtree(u, e);
				int mx = L <= R ? tr->query(L, R + 1) : -inf, bm = -inf;
				rep(w, 0, n) if (isAnc(u, w) && !(e && w == u)) bm = max(bm, bv[w]);
				assert(mx == bm);
			}
		}
	}
	{
		int n = 200000; vector<vi> g(n);
		rep(i, 1, n) { int p = rnd(0, i - 1); g[i].push_back(p), g[p].push_back(i); }
		HLD h(g); ll s = 0;
		rep(q, 0, 50000) { auto v = h.path(rnd(0, n - 1), rnd(0, n - 1)); s += sz(v); }
		printf("avg segs on random 2e5 tree: %.2f\n", s / 5e4);
	}
	printf("HLD OK, max segs small trees %d\n", segsMax);
}
