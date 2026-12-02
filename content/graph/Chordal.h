/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Tarjan, Yannakakis 1984 (maximum cardinality search)
 * Description: Checks if a simple undirected graph is chordal (every cycle
 *  of length $\ge 4$ has a chord). Returns a perfect elimination order:
 *  for each v, its neighbours later in the order form a clique. Returns empty
 *  if not chordal. With it, max clique = chromatic number =
 *  $\max_v$ (1 + \#later neighbours); greedy coloring in reverse order is optimal.
 * Usage: vi ord = chordal(g); // g = adjacency lists, nodes 0..n-1
 * Time: O((V + E) \log V)
 * Status: stress-tested against brute force
 */
#pragma once

vi chordal(vector<vi>& g) {
	int n = sz(g), mx = 0;
	vi w(n), pos(n, -1), ord(n);
	vector<vi> B(n + 1), s = g;
	rep(i,0,n) B[0].push_back(i), sort(all(s[i]));
	for (int i = n - 1; i >= 0; i--) {
		int v = -1;
		while (v < 0) {
			if (B[mx].empty()) { mx--; continue; }
			v = B[mx].back(), B[mx].pop_back();
			if (pos[v] >= 0 || w[v] != mx) v = -1;
		}
		pos[v] = i, ord[i] = v;
		for (int u : g[v]) if (pos[u] < 0)
			B[++w[u]].push_back(u), mx = max(mx, w[u]);
	}
	for (int v : ord) {
		int p = -1;
		for (int u : g[v]) if (pos[u] > pos[v] &&
				(p < 0 || pos[u] < pos[p])) p = u;
		if (p >= 0) for (int u : g[v]) if (pos[u] > pos[p] &&
				!binary_search(all(s[p]), u)) return {};
	}
	return ord;
}
