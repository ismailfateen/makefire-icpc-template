/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Henzinger, King (1995); Euler tour stored in a treap
 * Description: Dynamic forest on n vertices (0-indexed) with vertex weights
 *  (initially 1, so sums are sizes). link(u, v) adds edge (u, v) (must
 *  not be connected), cut(u, v) removes an existing edge, conn(u, v),
 *  comp(u) = total weight of u's tree, sub(v, p) = total weight of the
 *  subtree of v when the tree is rooted at its neighbour p, setW(u, x).
 *  \textbf{Use for} a forest with link/cut where queries are about whole subtrees /
 *  components (subtree sum after re-rooting, component size). For path queries use
 *  LinkCutPath.h.
 * Usage: ETT t(n); t.link(0, 1); t.sub(1, 0); t.cut(1, 0);
 * Time: O(\log N) expected per operation
 * Status: stress-tested against brute force
 */
#pragma once

struct ETT {
	struct N { int l, r, p, s; unsigned y; ll w, a; };
	vector<N> t{N{}}; map<pii, int> id; mt19937 gen{7};
	int mk(ll w) {
		t.push_back({0, 0, 0, 1, (unsigned)gen(), w, w});
		return sz(t) - 1;
	}
	ETT(int n) { rep(i,0,n) mk(1); }
	int pull(int x) {
		N& n = t[x];
		n.s = 1 + t[n.l].s + t[n.r].s;
		n.a = n.w + t[n.l].a + t[n.r].a;
		t[n.l].p = t[n.r].p = x;
		return x;
	}
	int mg(int a, int b) {
		if (!a || !b) return a ^ b;
		if (t[a].y > t[b].y) return t[a].r = mg(t[a].r, b), pull(a);
		return t[b].l = mg(a, t[b].l), pull(b);
	}
	pii split(int x, int k) { // first k nodes, rest
		if (!x) return {0, 0};
		if (t[t[x].l].s >= k) {
			auto [a, b] = split(t[x].l, k);
			t[x].l = b; return {a, pull(x)};
		}
		auto [a, b] = split(t[x].r, k - t[t[x].l].s - 1);
		t[x].r = a; return {pull(x), b};
	}
	int root(int x) { while (t[x].p) x = t[x].p; return x; }
	pair<int, ll> pos(int x) { // # nodes, weight before x
		int k = t[t[x].l].s; ll w = t[t[x].l].a;
		for (; t[x].p; x = t[x].p) if (t[t[x].p].r == x) {
			int q = t[x].p;
			k += t[t[q].l].s + 1, w += t[t[q].l].a + t[q].w;
		}
		return {k, w};
	}
	pii cutAt(int x) { // splits x's tour right before x
		auto [a, b] = split(root(x), pos(x).first);
		t[a].p = t[b].p = 0; return {a, b};
	}
	int reroot(int u) { auto [a, b] = cutAt(u); return mg(b, a); }
	void link(int u, int v) {
		int x = id[{u, v}] = mk(0), y = id[{v, u}] = mk(0);
		t[mg(mg(reroot(u + 1), x), mg(reroot(v + 1), y))].p = 0;
	}
	void cut(int u, int v) {
		int x = id[{u, v}], y = id[{v, u}];
		id.erase({u, v}), id.erase({v, u}), reroot(u + 1);
		auto [a, b] = cutAt(x);
		b = split(b, 1).second, t[b].p = 0;
		auto [c, d] = cutAt(y);
		d = split(d, 1).second, t[d].p = t[c].p = 0;
		t[mg(a, d)].p = 0;
	}
	bool conn(int u, int v) { return root(u + 1) == root(v + 1); }
	ll comp(int u) { return t[root(u + 1)].a; }
	ll sub(int v, int p) {
		t[reroot(p + 1)].p = 0;
		return pos(id[{v, p}]).second - pos(id[{p, v}]).second;
	}
	void setW(int u, ll x) {
		t[++u].w = x;
		for (; u; u = t[u].p) pull(u);
	}
};
