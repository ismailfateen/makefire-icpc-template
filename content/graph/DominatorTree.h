/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Lengauer-Tarjan, https://tanujkhattar.wordpress.com/2016/01/11/dominator-tree-of-a-directed-graph/
 * Description: Dominator tree of a directed graph from source s. d dominates v
 *  if every path s $\to$ v passes through d. Returns idom[v], the closest strict
 *  dominator (parent in the dominator tree); -1 for s and unreachable nodes.
 *  E.g. v is a cut vertex for reaching w iff v is an ancestor of w.
 * Usage: vi idom = dominators(g, s);
 * Time: O((N + M) \log N)
 * Status: stress-tested against brute force
 */
#pragma once

vi dominators(vector<vi>& g, int s) {
	int n = sz(g), t = 0;
	vi id(n, -1), rv, p(n), sd(n), dm(n), f(n), lb(n);
	vi res(n, -1);
	vector<vi> rg(n), bk(n);
	auto dfs = [&](int u, auto& d) -> void {
		id[u] = t++, rv.push_back(u);
		for (int v : g[u]) {
			if (id[v] < 0) d(v, d), p[id[v]] = id[u];
			rg[id[v]].push_back(id[u]);
		}
	};
	dfs(s, dfs);
	iota(all(f), 0), lb = sd = f;
	auto F = [&](int u, int x, auto& h) -> int {
		if (f[u] == u) return x ? -1 : u;
		int v = h(f[u], x + 1, h);
		if (v < 0) return u;
		if (sd[lb[f[u]]] < sd[lb[u]]) lb[u] = lb[f[u]];
		f[u] = v;
		return x ? v : lb[u];
	};
	for (int i = t; i--;) {
		for (int w : rg[i]) sd[i] = min(sd[i], sd[F(w, 0, F)]);
		if (i) bk[sd[i]].push_back(i);
		for (int w : bk[i]) {
			int v = F(w, 0, F);
			dm[w] = sd[v] == sd[w] ? sd[w] : v;
		}
		if (i) f[i] = p[i];
	}
	rep(i,1,t) {
		if (dm[i] != sd[i]) dm[i] = dm[dm[i]];
		res[rv[i]] = rv[dm[i]];
	}
	return res;
}
