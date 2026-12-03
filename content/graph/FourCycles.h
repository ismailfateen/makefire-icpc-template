/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (degree ordering), see also Triangles.h
 * Description: Counts 4-cycles (C4, unordered vertex sets with a cyclic
 *  order, i.e. $K_4$ has 3) in a simple undirected graph on n nodes
 *  (0-indexed, each edge once, no self-loops / multi-edges; dedupe
 *  first). Vertices are ranked by degree; each cycle is counted once,
 *  at its top-ranked vertex u, as a pair of paths u-v-w with v, w
 *  ranked below u (w = vertex opposite u).
 * Usage: ll c = fourCycles(n, ed); // vector<pii>
 * Time: $O(M \sqrt M)$
 * Status: stress-tested vs O(n^4) brute (30k graphs, n<=12, all
 *  densities), $K_n$ = 3 C(n,4), $K_{a,b}$ = C(a,2) C(b,2); m=2e5
 *  random / hubs / $K_{632}$ / $K_{447,447}$ / star each <= 0.11s
 */
#pragma once

ll fourCycles(int n, const vector<pii>& ed) {
	vi deg(n), rk(n), cnt(n); vector<vi> g(n); ll r = 0;
	for (auto [a, b] : ed)
		deg[a]++, deg[b]++, g[a].push_back(b), g[b].push_back(a);
	iota(all(rk), 0);
	sort(all(rk), [&](int a, int b) { return deg[a] < deg[b]; });
	vi pos(n);
	rep(i,0,n) pos[rk[i]] = i;
	rep(u,0,n) {
		for (int v : g[u]) if (pos[v] < pos[u])
			for (int w : g[v]) if (pos[w] < pos[u]) r += cnt[w]++;
		for (int v : g[u]) if (pos[v] < pos[u])
			for (int w : g[v]) cnt[w] = 0;
	}
	return r;
}
