/**
 * Author: Simon Lindholm
 * Date: 2019-12-31
 * License: CC0
 * Source: folklore
 * Description: Eulerian path/cycle in a directed or undirected graph.
 *  gr[u] holds (v, edge id) with ids 0..nedges-1; for undirected graphs add each
 *  edge at both ends with the same id. Returns the nodes (nedges+1 of them) of a
 *  walk from src using every edge exactly once, ending at src if it is a cycle,
 *  or an empty list if no such walk starts at src. For a path, src must be the
 *  start (odd degree / out = in + 1). To get edge ids back, add .second to s and ret.
 * Usage: vi w = eulerWalk(gr, m, src);
 * Time: O(V + E)
 * Status: stress-tested
 */
#pragma once

vi eulerWalk(vector<vector<pii>>& gr, int nedges, int src=0) {
	int n = sz(gr);
	vi D(n), its(n), eu(nedges), ret, s = {src};
	D[src]++; // to allow Euler paths, not just cycles
	while (!s.empty()) {
		int x = s.back(), y, e, &it = its[x], end = sz(gr[x]);
		if (it == end){ ret.push_back(x); s.pop_back(); continue; }
		tie(y, e) = gr[x][it++];
		if (!eu[e]) {
			D[x]--, D[y]++;
			eu[e] = 1; s.push_back(y);
		}}
	for (int x : D) if (x < 0 || sz(ret) != nedges+1) return {};
	return {ret.rbegin(), ret.rend()};
}
