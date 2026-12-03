/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Small-to-large merging (DSU on tree). Each node keeps a container,
 *  always pour the smaller one into the bigger one; swapping std containers is $O(1)$.
 *  Each element moves $O(\log N)$ times. Example: number of distinct colors in every subtree.
 *  Works the same with map<int,int> (counts) or multiset; answer queries
 *  about u right after its children are merged.
 *  Recursive, so a 2e5-node path needs ~32 MB stack (crashes with
 *  Linux's default 8 MB; ok where stack = memory limit).
 * Usage: S.assign(n, {}); dfs(0, -1, g, col, ans);
 * Time: O(N \log^2 N) with set/map
 * Status: CSES; stress-tested vs brute subtree sets (n<=15); n=2e5
 *  path / random / binary tree 0.03-0.1s (64 MB stack)
 */
#pragma once

vector<set<int>> S;
void dfs(int u, int p, vector<vi>& g, vi& col, vi& ans) {
	S[u].insert(col[u]);
	for (int v : g[u]) if (v != p) {
		dfs(v, u, g, col, ans);
		if (sz(S[v]) > sz(S[u])) swap(S[u], S[v]);
		for (int x : S[v]) S[u].insert(x);
		S[v].clear();
	}
	ans[u] = sz(S[u]);
}
