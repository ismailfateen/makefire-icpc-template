/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Euler-tour flattening of a rooted tree (iterative, no recursion).
 *  Subtree of $u$ is the half-open range [tin[u], tout[u]) of positions; ord[tin[u]] = u.
 *  anc(a, b) is true iff $a$ is an ancestor of $b$ (or $a = b$). par[root] = -1.
 *  Subtree sums: point update at tin[u], range query [tin[u], tout[u]) on a
 *  Fenwick/segtree. Path-to-root sums: to add $x$ at node $u$, add $x$ at tin[u] and $-x$
 *  at tout[u]; then sum of values on path root..v = sum of positions $0 \dots$ tin[v] inclusive
 *  (= FT.query(tin[v]) with this notebook's inclusive FenwickTree.h).
 *  With $S(x)$ = that root..x sum, path sum $u,v$ = $S(u)+S(v)-2S(l)+val(l)$, $l$ = LCA.
 * Usage: Flatten f(adj, root); f.tin[u]; f.anc(a, b);
 * Time: O(N)
 * Status: stress-tested against brute force
 */
#pragma once

struct Flatten {
	vi tin, tout, ord, par, dep;
	Flatten(vector<vi>& g, int r = 0) : tin(sz(g)), tout(sz(g)),
			par(sz(g), -1), dep(sz(g)) {
		vi st{r}, it(sz(g));
		tin[r] = 0; ord.push_back(r);
		while (sz(st)) {
			int u = st.back();
			if (it[u] == sz(g[u])) { tout[u] = sz(ord); st.pop_back(); continue; }
			int v = g[u][it[u]++];
			if (v == par[u]) continue;
			par[v] = u, dep[v] = dep[u] + 1, tin[v] = sz(ord);
			ord.push_back(v); st.push_back(v);
		}
	}
	bool anc(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }
};
