/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Centroid decomposition. build(solve) calls solve(c) once per centroid c;
 *  inside solve, walk from c only through vertices with !dead[v] (c itself is already dead).
 *  Each vertex is in $O(\log N)$ centroid components, so anything linear
 *  in the component size per call is $O(N \log N)$ total.
 *  Path counting: in solve(c), dfs each child subtree, combine with the counts
 *  from earlier subtrees, then add that subtree's counts.
 *  par[c] = parent in the centroid tree (-1 at root): for "nearest marked vertex"
 *  style queries, walk up par[] and use dist(v, anc) via LCA.
 * Usage: CD cd(g); cd.build([\&](int c) { ... });
 * Time: O(N \log N) plus the work in solve
 * Status: stress-tested against brute force (count paths of length k)
 */
#pragma once

struct CD {
	vector<vi>& g; vi sub, dead, par;
	CD(vector<vi>& g) : g(g), sub(sz(g)), dead(sz(g)), par(sz(g), -1) {}
	int calc(int u, int p) {
		sub[u] = 1;
		for (int v : g[u]) if (v != p && !dead[v]) sub[u] += calc(v, u);
		return sub[u];
	}
	int find(int u, int p, int tot) {
		for (int v : g[u]) if (v != p && !dead[v] && 2 * sub[v] > tot)
			return find(v, u, tot);
		return u;
	}
	template<class F> void build(F solve, int u = 0, int p = -1) {
		int c = find(u, -1, calc(u, -1));
		par[c] = p; dead[c] = 1; solve(c);
		for (int v : g[c]) if (!dead[v]) build(solve, v, c);
	}
};
