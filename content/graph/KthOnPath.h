/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: k-th vertex on the tree path u $\to$ v (k = 0 gives u),
 *  or -1 if k > dist(u, v). Uses treeJump / lca from BinaryLifting.h
 *  (P[root] = root, dep[root] = 0); dist(u, v) = a + b in the code.
 * Usage: vector<vi> t = treeJump(P);
 *  int x = kthOnPath(t, dep, u, v, k);
 * Time: $O(\log N)$
 * Status: stress-tested vs explicit path walk (random trees n<=40,
 *  all u, v, k); n=2e5 deep tree + 2e5 queries 0.05s
 */
#pragma once

#include "BinaryLifting.h"

int kthOnPath(vector<vi>& t, vi& dep, int u, int v, int k) {
	int l = lca(t, dep, u, v), a = dep[u] - dep[l];
	int b = dep[v] - dep[l];
	if (k > a + b) return -1;
	return k <= a ? jmp(t, u, k) : jmp(t, v, a + b - k);
}
