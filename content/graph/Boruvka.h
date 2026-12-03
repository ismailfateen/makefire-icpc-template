/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (Boruvka 1926)
 * Description: Minimum spanning forest on nodes 0..n-1 when the
 *  graph is implicit (complete graph with formula weights, geometry,
 *  XOR, ...). Each round calls cheap(comp, k): comp[v] in [0, k) is
 *  v's current component; it must return a list containing, for
 *  each component c that has an edge leaving it, ONE minimum-weight
 *  edge (w, u, v) with comp[u] = c != comp[v] (and nothing else).
 *  Ties may be broken arbitrarily. Returns \{total weight, edges\};
 *  fewer than n-1 edges iff disconnected. $\le \log_2 n + 1$ rounds.
 * Usage: auto [w, es] = boruvka<ll>(n, [\&](vi\& comp, int k) {
 *  vector<tuple<ll,int,int>> r; ...; return r; });
 * Time: $O(\log N \cdot (N + \text{cost of cheap}))$
 * Status: stress-tested vs Kruskal (n<=12, random graphs with many
 *  ties, multi-edges, self-loops, disconnected, n=0/1, 3e4 cases);
 *  XOR trie hook vs Prim (n<=40 / 2000) and XorMST.h (n=2e5, 1.5s);
 *  n=2e5 m=6e5 explicit-edge hook 0.04s
 */
#pragma once

#include "../data-structures/UnionFind.h"

template<class T, class F>
pair<T, vector<pii>> boruvka(int n, F cheap) {
	UF uf(n); T tot = 0; vector<pii> res; vi comp(n);
	for (bool ch = 1; ch;) {
		ch = 0; vi id(n, -1); int k = 0;
		rep(v,0,n) {
			int r = uf.find(v);
			if (id[r] < 0) id[r] = k++;
			comp[v] = id[r];
		}
		for (auto [w, u, v] : cheap(comp, k)) if (uf.join(u, v))
			tot += w, res.push_back({u, v}), ch = 1;
	}
	return {tot, res};
}
