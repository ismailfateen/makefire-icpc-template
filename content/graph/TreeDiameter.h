/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Diameter of a tree with non-negative edge weights by two
 *  sweeps. g[u] holds (v, w). Returns (length, path), path goes from one endpoint
 *  to the other (path.front(), path.back() are the endpoints). Only looks at the
 *  component of node 0. Unweighted: use $w = 1$. The center is the middle of path.
 * Usage: auto [len, path] = diameter(g);
 * Time: O(N)
 * Status: stress-tested against brute force
 */
#pragma once

pair<ll, vi> diameter(vector<vector<pii>>& g) {
	int n = sz(g); vi par(n); vector<ll> d(n);
	auto far = [&](int s) {
		fill(all(d), -1); d[s] = 0; par[s] = -1; vi q{s};
		rep(i,0,sz(q)) for (auto [v, w] : g[q[i]]) if (d[v] < 0)
			d[v] = d[q[i]] + w, par[v] = q[i], q.push_back(v);
		return int(max_element(all(d)) - d.begin());
	};
	int b = far(far(0));
	vi path;
	for (int x = b; x != -1; x = par[x]) path.push_back(x);
	return {d[b], path};
}
