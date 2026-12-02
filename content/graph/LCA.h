/**
 * Author: chilli, pajenegod
 * Date: 2020-02-20
 * License: CC0
 * Source: Folklore
 * Description: Lowest common ancestors in a tree rooted at 0, via Euler tour
 *  and RMQ. C is the adjacency list of the tree (0-indexed), either directed
 *  (parent $\to$ child) or undirected. lca(a, b) returns the LCA node; time[v] is
 *  the DFS preorder index of v. Recursive DFS (depth up to N). For distances,
 *  compute depth yourself: depth[a] + depth[b] - 2 depth[lca(a, b)].
 * Usage: LCA lca(g); int l = lca.lca(a, b);
 * Time: $O(N \log N + Q)$
 * Status: stress-tested
 */
#pragma once

#include "../data-structures/RMQ.h"

struct LCA {
	int T = 0;
	vi time, path, ret;
	RMQ<int> rmq;

	LCA(vector<vi>& C) : time(sz(C)), rmq((dfs(C,0,-1), ret)) {}
	void dfs(vector<vi>& C, int v, int par) {
		time[v] = T++;
		for (int y : C[v]) if (y != par) {
			path.push_back(v), ret.push_back(time[v]);
			dfs(C, y, v);
		}
	}

	int lca(int a, int b) {
		if (a == b) return a;
		tie(a, b) = minmax(time[a], time[b]);
		return path[rmq.query(a, b)];
	}
	//dist(a,b){return depth[a] + depth[b] - 2*depth[lca(a,b)];}
};
