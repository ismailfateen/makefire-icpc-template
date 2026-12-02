/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore, https://codeforces.com/blog/entry/53170
 * Description: Heavy-light decomposition rooted at r. Node v gets position
 *  pos[v]; heavy paths are contiguous (top first) and subtree(v) is one closed
 *  interval. path(u, v) gives $O(\log N)$ closed intervals [l, r] in order from
 *  u to v; if rev, walk it from r down to l (only matters for non-commutative
 *  ops, keep up/down aggregates in the segtree). e = true: values on edges,
 *  edge (par[v], v) stored at pos[v], lca excluded. Works with any segtree over
 *  positions (put the value of v at index pos[v]).
 * Usage: HLD h(g); vi a(n); rep(v,0,n) a[h.pos[v]] = val[v];
 *  Node* t = new Node(a, 0, n); // LazySegmentTree.h
 *  for (auto [l, r, rev] : h.path(u, v)) t->add(l, r + 1, x);
 *  auto [l, r] = h.subtree(v); int mx = t->query(l, r + 1);
 * Time: O(N) build, $O(\log N)$ segments per path.
 * Status: stress-tested (incl. ordered composition)
 */
#pragma once

struct HLD {
	int t = 0;
	vi par, dep, siz, hv, top, pos;
	HLD(vector<vi>& g, int r = 0) : par(sz(g), -1), dep(sz(g)),
		siz(sz(g), 1), hv(sz(g), -1), top(sz(g)), pos(sz(g)) {
		dfs(g, r), dec(g, r, r);
	}
	void dfs(vector<vi>& g, int u) {
		for (int v : g[u]) if (v != par[u]) {
			par[v] = u, dep[v] = dep[u] + 1, dfs(g, v);
			siz[u] += siz[v];
			if (hv[u] < 0 || siz[v] > siz[hv[u]]) hv[u] = v;
		}
	}
	void dec(vector<vi>& g, int u, int h) {
		top[u] = h, pos[u] = t++;
		if (hv[u] >= 0) dec(g, hv[u], h);
		for (int v : g[u])
			if (v != par[u] && v != hv[u]) dec(g, v, v);
	}
	int lca(int u, int v) {
		for (; top[u] != top[v]; u = par[top[u]])
			if (dep[top[u]] < dep[top[v]]) swap(u, v);
		return dep[u] < dep[v] ? u : v;
	}
	pii subtree(int v, bool e = 0) {
		return {pos[v] + e, pos[v] + siz[v] - 1};
	}
	vector<array<int, 3>> path(int u, int v, bool e = 0) {
		vector<array<int, 3>> a, b;
		while (top[u] != top[v]) {
			bool s = dep[top[u]] < dep[top[v]];
			int& w = s ? v : u;
			(s ? b : a).push_back({pos[top[w]], pos[w], !s});
			w = par[top[w]];
		}
		bool s = dep[u] < dep[v];
		int l = pos[s ? u : v] + e, r = pos[s ? v : u];
		if (l <= r) (s ? b : a).push_back({l, r, !s});
		a.insert(a.end(), b.rbegin(), b.rend());
		return a;
	}
};
