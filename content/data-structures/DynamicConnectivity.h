/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (segment tree over time + rollback DSU)
 * Description: Offline dynamic connectivity on vertices 0..n-1. Op \{t, u, v\}:
 *  t = 0 adds edge (u, v), t = 1 removes a currently present copy of it (u, v
 *  in any order, multi-edges ok), t = 2 asks if u, v are connected.
 *  res[i] = 1/0 for t = 2 ops, -1 for other ops. At a leaf,
 *  the number of components is n - uf.time() / 2.
 *  \textbf{Use for} ``offline dynamic connectivity'': edges are added and removed,
 *  queries ask connected / number of components, everything known in advance. Online on
 *  a forest: LinkCutTree.h or EulerTourTree.h. Adapt: anything with a rollback DS
 *  (bipartiteness via parity DSU, xor basis) fits the same segment tree over time.
 * Usage: vi res = dynCon(n, ops);
 * Time: O(Q \log Q \log N)
 * Status: stress-tested against brute force
 */
#pragma once

#include "UnionFindRollback.h"

vi dynCon(int n, vector<array<int, 3>> ops) {
	int q = sz(ops), N = 1;
	while (N < q) N *= 2;
	vector<vector<pii>> e(2 * N);
	map<pii, vi> st;
	auto ins = [&](int l, int r, pii x) {
		for (l += N, r += N; l < r; l /= 2, r /= 2) {
			if (l & 1) e[l++].push_back(x);
			if (r & 1) e[--r].push_back(x);
		}
	};
	rep(i,0,q) {
		auto [t, u, v] = ops[i];
		pii x(min(u, v), max(u, v));
		if (t == 0) st[x].push_back(i);
		if (t == 1) ins(st[x].back(), i, x), st[x].pop_back();
	}
	for (auto& [x, s] : st) for (int l : s) ins(l, q, x);
	RollbackUF uf(n); vi res(q, -1);
	auto go = [&](int x, auto& f) -> void {
		int t = uf.time(), i = x - N;
		for (auto [u, v] : e[x]) uf.join(u, v);
		if (x < N) f(2 * x, f), f(2 * x + 1, f);
		else if (i < q && ops[i][0] == 2)
			res[i] = uf.find(ops[i][1]) == uf.find(ops[i][2]);
		uf.rollback(t);
	};
	go(1, go);
	return res;
}
