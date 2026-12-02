/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: AHU algorithm
 * Description: Rooted tree isomorphism: treeHash(g, r) gives an id equal for
 *  equal shapes (no collisions; ids shared via mp, so hash all trees with
 *  the same mp). Unrooted: hash at the 1 or 2 centroids. ids of every subtree
 *  are computed on the way, store them if needed.
 * Usage: bool iso = unrootedHash(g1) == unrootedHash(g2);
 * Time: O(N \log N)
 * Status: stress-tested against brute force
 */
#pragma once

map<vi, int> mp;
int treeHash(vector<vi>& g, int u, int p = -1) {
	vi c;
	for (int v : g[u])
		if (v != p) c.push_back(treeHash(g, v, u));
	sort(all(c));
	return mp.emplace(c, sz(mp)).first->second;
}
pii unrootedHash(vector<vi>& g) {
	int n = sz(g); vi s(n, 1), c;
	auto dfs = [&](int u, int p, auto& f) -> void {
		int m = 0;
		for (int v : g[u]) if (v != p)
			f(v, u, f), s[u] += s[v], m = max(m, s[v]);
		if (2 * max(m, n - s[u]) <= n) c.push_back(u);
	};
	dfs(0, -1, dfs);
	int a = treeHash(g, c[0]);
	int b = sz(c) > 1 ? treeHash(g, c[1]) : -1;
	return {min(a, b), max(a, b)};
}
