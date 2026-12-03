/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (BFS from every vertex)
 * Description: Shortest cycle, n nodes (0-indexed), ed = edge list.
 *  girth: unweighted, cycle length; minCycle: weights $w \ge 0$, cycle
 *  weight. dir = 0: undirected, each edge once; a self-loop is a cycle
 *  of length 1 and two parallel edges one of length 2 (dedupe and drop
 *  loops first if those do not count). dir = 1: directed cycles
 *  (loop = 1, u$\to$v$\to$u = 2). Returns INT\_MAX / INF if acyclic.
 *  For undirected, non-tree edge (a, b) of the BFS/Dijkstra tree of s
 *  gives d[a]+d[b]+w; directed: edge a$\to$s gives d[a]+w.
 *  Shortest odd cycle (undirected girth only): count only edges with
 *  d[u] = d[v] (gives 2d[u]+1). Shortest even cycle: not this way.
 * Usage: int g = girth(n, ed); // vector<pii>
 *  ll c = minCycle(n, wed, 1); // vector<tuple<int,int,ll>>
 * Time: $O(NM)$ for girth, $O(NM \log N)$ for minCycle
 * Status: stress-tested vs simple-cycle enumeration (40k cases, n<=7,
 *  loops, multi-edges, complete, dir/undir, 0 weights, odd variant);
 *  n=m=5000: girth <= 0.16s, minCycle <= 1.4s (undirected tree)
 */
#pragma once

int girth(int n, const vector<pii>& ed, bool dir = 0) {
	vector<vector<pii>> g(n);
	rep(i,0,sz(ed)) {
		auto [a, b] = ed[i];
		g[a].push_back({b, i});
		if (!dir) g[b].push_back({a, i});
	}
	int best = INT_MAX; vi d(n), pe(n), q;
	rep(s,0,n) {
		fill(all(d), -1), d[s] = 0, pe[s] = -1, q = {s};
		rep(i,0,sz(q)) {
			int u = q[i];
			if (dir ? d[u] + 1 >= best : 2 * d[u] >= best) break;
			for (auto [v, e] : g[u]) {
				if (d[v] < 0)
					d[v] = d[u] + 1, pe[v] = e, q.push_back(v);
				else if (dir ? v == s : e != pe[u])
					best = min(best, d[u] + d[v] + 1);
			}
		}
	}
	return best;
}

const ll INF = LLONG_MAX / 4;
ll minCycle(int n, vector<tuple<int, int, ll>>& ed,
		bool dir = 0) {
	vector<vector<pii>> g(n);
	rep(i,0,sz(ed)) {
		auto [a, b, w] = ed[i];
		g[a].push_back({b, i});
		if (!dir) g[b].push_back({a, i});
	}
	ll best = INF; vector<ll> d(n); vi pe(n);
	rep(s,0,n) {
		fill(all(d), INF), fill(all(pe), -1), d[s] = 0;
		priority_queue<pair<ll, int>> pq; pq.push({0, s});
		while (sz(pq)) {
			auto [du, u] = pq.top(); pq.pop(); du = -du;
			if (du > d[u]) continue;
			if ((dir ? du : 2 * du) > best) break;
			for (auto [v, e] : g[u]) {
				ll nd = du + get<2>(ed[e]);
				if (nd < d[v]) d[v] = nd, pe[v] = e, pq.push({-nd, v});
			}
		}
		rep(i,0,sz(ed)) {
			auto [a, b, w] = ed[i];
			if (d[a] < INF && d[b] < INF &&
					(dir ? b == s : pe[a] != i && pe[b] != i))
				best = min(best, d[a] + d[b] + w);
		}
	}
	return best;
}
