/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Sleator, Tarjan; folklore array implementation
 * Description: Link-cut tree on a forest of n vertices (0-indexed) with
 *  vertex values (initially 0) and path aggregates. link(u, v) adds edge
 *  (u, v) (must not be connected), cut(u, v) removes an existing edge,
 *  conn(u, v) tells if connected, set(u, x) sets a value, add(u, v, x) adds x
 *  to every vertex on the u-v path, query(u, v) returns \{sum, max\} on the path
 *  (must be connected), lca(r, u, v) is the LCA when rooted at r.
 *  For other aggregates, edit pull/app (lazy must distribute over the
 *  aggregate; for non-commutative ones also keep a reversed aggregate).
 *  For edge values, add a vertex per edge.
 *  \textbf{Use for} ``link-cut tree'': dynamic tree with path updates/queries,
 *  re-rooting, LCA in a changing forest, dynamic MST (one extra vertex per edge
 *  carrying its weight).
 * Usage: LinkCutPath t(n); t.link(0, 1); t.add(0, 1, 5); t.query(1, 0)[0];
 * Time: amortized O(\log N) per operation
 * Status: stress-tested against brute force
 */
#pragma once

struct LinkCutPath {
	struct T { int c[2] = {}, p = 0, n = 0, r = 0;
		ll v = 0, s = 0, mx = LLONG_MIN, ad = 0; };
	vector<T> t; vi st;
	LinkCutPath(int n) : t(n + 1) {
		rep(i,1,n+1) t[i].n = 1, t[i].mx = 0;
	}
	bool isRoot(int x) {
		int p = t[x].p; return t[p].c[0] != x && t[p].c[1] != x;
	}
	void app(int x, ll a) {
		if (!x) return;
		T& y = t[x]; y.v += a, y.s += a * y.n, y.mx += a, y.ad += a;
	}
	void flip(int x) { swap(t[x].c[0], t[x].c[1]), t[x].r ^= 1; }
	void pull(int x) {
		T &y = t[x], &l = t[y.c[0]], &r = t[y.c[1]];
		y.n = 1 + l.n + r.n, y.s = y.v + l.s + r.s;
		y.mx = max({y.v, l.mx, r.mx});
	}
	void push(int x) {
		for (int c : t[x].c) if (c) {
			if (t[x].r) flip(c);
			app(c, t[x].ad);
		}
		t[x].r = 0, t[x].ad = 0;
	}
	void rot(int x) {
		int p = t[x].p, g = t[p].p, d = t[p].c[1] == x;
		int b = t[x].c[!d];
		if (!isRoot(p)) t[g].c[t[g].c[1] == p] = x;
		t[x].p = g, t[p].c[d] = b, t[x].c[!d] = p, t[p].p = x;
		if (b) t[b].p = p;
		pull(p), pull(x);
	}
	void splay(int x) {
		st = {x};
		for (int y = x; !isRoot(y); y = t[y].p) st.push_back(t[y].p);
		while (sz(st)) push(st.back()), st.pop_back();
		for (int p, g; !isRoot(x); rot(x)) {
			p = t[x].p, g = t[p].p;
			if (!isRoot(p))
				rot((t[g].c[1] == p) == (t[p].c[1] == x) ? p : x);
		}
	}
	int access(int x) {
		int y = 0;
		for (int z = x; z; y = z, z = t[z].p)
			splay(z), t[z].c[1] = y, pull(z);
		splay(x); return y;
	}
	void reroot(int x) { access(x), flip(x); }
	int root(int x) {
		access(x);
		for (push(x); t[x].c[0]; push(x)) x = t[x].c[0];
		splay(x); return x;
	}
	bool conn(int u, int v) { return root(u + 1) == root(v + 1); }
	void link(int u, int v) { reroot(u + 1), t[u + 1].p = v + 1; }
	void cut(int u, int v) {
		reroot(u + 1), access(v + 1);
		t[v + 1].c[0] = t[u + 1].p = 0, pull(v + 1);
	}
	void set(int u, ll x) { access(++u), t[u].v = x, pull(u); }
	int path(int u, int v) {
		reroot(u + 1), access(v + 1); return v + 1;
	}
	void add(int u, int v, ll x) { app(path(u, v), x); }
	array<ll, 2> query(int u, int v) {
		int x = path(u, v); return {t[x].s, t[x].mx};
	}
	int lca(int r, int u, int v) {
		reroot(r + 1), access(u + 1); return access(v + 1) - 1;
	}
};
