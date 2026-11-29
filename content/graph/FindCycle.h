/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Finds one cycle, returned as vertices $c_0, c_1, \dots, c_{k-1}$ with
 *  edges $c_i \to c_{i+1}$ and $c_{k-1} \to c_0$; empty if none (acyclic / forest).
 *  For directed graphs g[u] = list of v; for undirected (findCycleU) g[u] holds (v, edge id), each edge added
 *  in both directions with the same id; only the tree edge's id is skipped, so
 *  parallel edges give a 2-cycle and self-loops a 1-cycle. Iterative, no recursion.
 * Usage: vi c = findCycle(g); vi c2 = findCycleU(gu);
 * Time: O(V + E)
 * Status: stress-tested against brute force
 */
#pragma once

vi findCycle(vector<vi>& g) {
	int n = sz(g); vi col(n), it(n);
	rep(s,0,n) if (!col[s]) {
		vi st{s}; col[s] = 1;
		while (sz(st)) {
			int u = st.back();
			if (it[u] == sz(g[u])) { col[u] = 2; st.pop_back(); continue; }
			int v = g[u][it[u]++];
			if (col[v] == 1) return vi(find(all(st), v), st.end());
			if (!col[v]) col[v] = 1, st.push_back(v);
		}
	}
	return {};
}

vi findCycleU(vector<vector<pii>>& g) {
	int n = sz(g); vi col(n), it(n), pe(n, -1);
	rep(s,0,n) if (!col[s]) {
		vi st{s}; col[s] = 1;
		while (sz(st)) {
			int u = st.back();
			if (it[u] == sz(g[u])) { col[u] = 2; st.pop_back(); continue; }
			auto [v, id] = g[u][it[u]++];
			if (id == pe[u]) continue;
			if (col[v] == 1) return vi(find(all(st), v), st.end());
			if (!col[v]) col[v] = 1, pe[v] = id, st.push_back(v);
		}
	}
	return {};
}
