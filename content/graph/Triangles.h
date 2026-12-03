/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (degree orientation)
 * Description: Counts triangles in a simple undirected graph on n
 *  nodes (0-indexed, each edge once, no self-loops / multi-edges;
 *  dedupe first). Calls f(a, b, c) once per triangle (some order of
 *  its vertices). Edges are oriented from lower to higher (deg, id),
 *  so every out-degree is $O(\sqrt M)$.
 * Usage: ll t = triangles(n, ed, [\&](int a, int b, int c) {});
 * Time: $O(M \sqrt M)$
 * Status: stress-tested vs O(n^3) brute (n<=12, all densities, each
 *  triangle seen exactly once); m=2e5 random / hubs+leaves / wheel /
 *  K\_632 (= C(632,3), n-2 for wheel) each under 0.07s
 */
#pragma once

template<class F>
ll triangles(int n, const vector<pii>& ed, F f) {
	vi deg(n), mark(n, -1); vector<vi> g(n); ll cnt = 0;
	for (auto [a, b] : ed) deg[a]++, deg[b]++;
	for (auto [a, b] : ed) {
		if (pii(deg[a], a) > pii(deg[b], b)) swap(a, b);
		g[a].push_back(b);
	}
	rep(a,0,n) {
		for (int b : g[a]) mark[b] = a;
		for (int b : g[a]) for (int c : g[b])
			if (mark[c] == a) cnt++, f(a, b, c);
	}
	return cnt;
}
