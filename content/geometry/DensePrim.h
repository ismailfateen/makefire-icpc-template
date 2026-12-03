/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Prim's algorithm, array version
 * Description: Minimum spanning tree of the complete graph on nodes
 *  0..n-1 where edge (i, j) has weight w(i, j) (symmetric; called only
 *  with $i \ne j$, about $n^2/2$ times). Returns \{total weight, par\}
 *  with par[0] = -1 and tree edges (i, par[i]) for $i \ge 1$. Use it
 *  instead of Kruskal when all $n^2$ edges exist, e.g. Euclidean MST of
 *  $n \le$ 5000-10000 points (for Manhattan MST see ManhattanMST.h).
 *  T = weight type; use ll for exact integer weights such as dist2 (MST
 *  under dist2 is also the Euclidean MST, but sum the real lengths).
 * Usage: auto [tot, par] = densePrim<double>(n, [\&](int i, int j) {
 *  return (p[i] - p[j]).dist(); });
 * Time: O(n^2) calls of w
 * Status: vs Kruskal on all edges: 3e4 random ll matrices (ties,
 *  negative, n $\le$ 40), 300 Euclidean sets (duplicates, collinear,
 *  n $\le$ 400, also dist2 tree); par checked to be a spanning tree of
 *  weight tot; n=5000 Euclidean 72 ms, n=1e4 275 ms
 */
#pragma once

template<class T, class F> pair<T, vi> densePrim(int n, F w) {
	vector<T> d(n, numeric_limits<T>::max()); vi par(n, -1);
	vector<bool> done(n); T tot = 0;
	if (n) d[0] = 0;
	rep(k,0,n) {
		int u = -1;
		rep(v,0,n) if (!done[v] && (u < 0 || d[v] < d[u])) u = v;
		done[u] = 1, tot += d[u];
		rep(v,0,n) if (!done[v]) {
			T x = w(u, v);
			if (x < d[v]) d[v] = x, par[v] = u;
		}
	}
	return {tot, par};
}
