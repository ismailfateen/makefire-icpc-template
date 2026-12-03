/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (bitset DP in 64-node chunks)
 * Description: Reachability in a directed graph g (0-indexed adjacency
 *  lists; cycles, loops, multi-edges ok). Returns \{cnt, ans\}:
 *  cnt[v] = number of nodes reachable from v (v itself included),
 *  ans[i] = can qs[i].first reach qs[i].second (offline). SCC
 *  condensation, then for each block of 64 target nodes one pass over
 *  the DAG in topological order ORing 64-bit masks.
 *  Memory O(N + M + Q). SCC.h recurses (depth up to n).
 * Usage: auto [cnt, ans] = dagReach(g, qs);
 * Time: $O((N + M) N / 64 + Q)$
 * Status: stress-tested vs BFS from every node (6000 cases, n<=70
 *  so 2 chunks, DAGs/cyclic/loops/multi-edges, n=0/1, q up to 300);
 *  n=5e4 + 1e5 queries: DAG m=5e4 0.24s, m=2e5 0.38s, cyclic 0.2s
 */
#pragma once

#include "SCC.h"

pair<vi, vector<bool>> dagReach(vector<vi>& g, vector<pii> qs = {}) {
	int n = sz(g);
	scc(g, [](vi&) {});
	vector<vi> h(ncomps), at(n / 64 + 1);
	rep(u,0,n) for (int v : g[u])
		if (comp[u] != comp[v]) h[comp[u]].push_back(comp[v]);
	rep(i,0,sz(qs)) at[qs[i].second / 64].push_back(i);
	vi cnt(n); vector<bool> ans(sz(qs));
	vector<uint64_t> m(ncomps);
	for (int b = 0; b < n; b += 64) {
		fill(all(m), 0);
		rep(v,b,min(n, b + 64)) m[comp[v]] |= 1ULL << (v - b);
		rep(c,0,ncomps) for (int d : h[c]) m[c] |= m[d];
		rep(v,0,n) cnt[v] += __builtin_popcountll(m[comp[v]]);
		for (int i : at[b / 64]) {
			auto [x, y] = qs[i];
			ans[i] = m[comp[x]] >> (y - b) & 1;
		}
	}
	return {cnt, ans};
}
