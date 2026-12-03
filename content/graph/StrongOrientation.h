/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: Robbins (1939); cp-algorithms "Strong orientation"
 * Description: Orients every edge of an undirected graph (0-indexed,
 *  loops and multi-edges ok) so that the number of SCCs is minimum;
 *  that minimum is cnt = number of 2-edge-connected components
 *  (= components + bridges). rev[i] = 0: ed[i].first -> second,
 *  1: reversed. Strongly connected orientation exists iff cnt == 1
 *  (connected + bridgeless). Each edge is oriented the way the DFS
 *  first walks it (tree edges down, back edges up). Recursive:
 *  depth up to n, needs a big stack for long paths.
 * Usage: StrongOrient so(n, ed); if (so.cnt == 1) ... so.rev[i]
 * Time: $O(N + M)$
 * Status: stress-tested vs all $2^M$ orientations (8000 cases, n<=6,
 *  m<=9, loops, multi-edges, disconnected, n=1), result SCC count
 *  checked with SCC.h; n=2e5 m=4e5 0.07s, 2e5-path 0.01s (big stack)
 */
#pragma once

struct StrongOrient {
	vector<vector<pii>> g; vi num, low; vector<bool> seen, rev;
	int T = 0, cnt = 0;
	StrongOrient(int n, vector<pii>& ed)
			: g(n), num(n), low(n), seen(sz(ed)), rev(sz(ed)) {
		rep(i,0,sz(ed)) {
			auto [a, b] = ed[i];
			g[a].push_back({b, i}), g[b].push_back({a, i});
		}
		rep(i,0,n) if (!num[i]) cnt++, dfs(i, ed);
	}
	void dfs(int u, vector<pii>& ed) {
		low[u] = num[u] = ++T;
		for (auto [v, i] : g[u]) if (!seen[i]) {
			seen[i] = 1, rev[i] = ed[i].first != u;
			if (num[v]) low[u] = min(low[u], num[v]);
			else {
				dfs(v, ed), low[u] = min(low[u], low[v]);
				cnt += low[v] > num[u];
			}
		}
	}
};
