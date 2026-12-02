/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Block-cut tree of an undirected graph (g[u] = list of v, both directions).
 *  Tree nodes 0..n-1 are the original vertices, nodes n..sz(t)-1 are the blocks
 *  (biconnected components); t[b] for a block b >= n lists its vertices, and vertex v
 *  is adjacent to every block containing it. v is an articulation point iff
 *  sz(t[v]) > 1. A block with exactly 2 vertices is a bridge unless that edge has
 *  a parallel copy. Isolated vertices are in no block. The result is a forest
 *  (one tree per component). Multi-edges and self-loops are fine. Recursive:
 *  depth up to $n$, for big $n$ raise the stack limit or rewrite iteratively.
 * Usage: BlockCut bc(g); int blocks = sz(bc.t) - n;
 * Time: O(V + E)
 * Status: stress-tested against brute force
 */
#pragma once

struct BlockCut {
	vector<vi> g, t; vi num, low, st; int T = 0;
	BlockCut(const vector<vi>& G) : g(G), t(sz(G)), num(sz(G)), low(sz(G)) {
		rep(i,0,sz(G)) if (!num[i]) dfs(i);
	}
	void add(int b, int x) { t[b].push_back(x), t[x].push_back(b); }
	void dfs(int u) {
		num[u] = low[u] = ++T; st.push_back(u);
		for (int v : g[u]) {
			if (num[v]) low[u] = min(low[u], num[v]);
			else {
				dfs(v); low[u] = min(low[u], low[v]);
				if (low[v] >= num[u]) {
					int b = sz(t), x; t.emplace_back();
					do x = st.back(), st.pop_back(), add(b, x); while (x != v);
					add(b, u);
				}
			}
		}
	}
};
