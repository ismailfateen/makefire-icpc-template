/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Havel (1955), Hakimi (1962)
 * Description: Builds a simple undirected graph (no loops/multi-edges)
 *  on nodes 0..n-1 where node i has degree d[i], or returns false
 *  if d is not graphic. Repeatedly joins the node of largest
 *  remaining degree k to the k next largest. Edges go to ed.
 *  (Just testing graphicness: Erdos-Gallai in chapter Math.)
 * Usage: vector<pii> ed; if (havelHakimi(d, ed)) ...
 * Time: $O((N + M) \log N)$, M = sum(d) / 2
 * Status: stress-tested: vs all graphs (n<=6, all 2.8e5 sequences
 *  with entries -1..n) and Erdos-Gallai (2e5 random, n<=14), output
 *  degrees + simplicity checked; n=2e5 M=1e6 0.12s, K\_2000 0.1s
 */
#pragma once

bool havelHakimi(const vi& d, vector<pii>& ed) {
	set<pii> s; ed.clear();
	rep(i,0,sz(d)) {
		if (d[i] < 0) return 0;
		s.insert({d[i], i});
	}
	while (sz(s)) {
		auto [k, v] = *s.rbegin(); s.erase(prev(s.end()));
		if (k > sz(s)) return 0;
		auto it = prev(s.end(), k);
		vector<pii> t(it, s.end()); s.erase(it, s.end());
		for (auto [x, u] : t) {
			if (!x) return 0;
			ed.push_back({v, u}), s.insert({x - 1, u});
		}
	}
	return 1;
}
