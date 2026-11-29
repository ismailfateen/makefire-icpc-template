/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Structure of a functional graph $i \to f[i]$ (0-indexed). For every node:
 *  cid = id of the cycle it ends in, dist = steps until it first reaches a cycle node
 *  (0 on a cycle), top = that first cycle node. cyc[id] lists the cycle in order
 *  ($f$ maps cyc[id][j] to cyc[id][j+1]), pos = index in cyc for cycle nodes (-1 otherwise).
 *  Cycle length of u = sz(cyc[cid[u]]). kth(tbl, u, k) = $f^k(u)$ for any $k$ up to $10^{18}$,
 *  with tbl = treeJump(f) from BinaryLifting.h.
 * Usage: FuncGraph G(f); auto tbl = treeJump(f); G.kth(tbl, u, k);
 * Time: O(N) to build, $O(\log N)$ per kth
 * Status: stress-tested against brute force
 */
#pragma once

#include "BinaryLifting.h"

struct FuncGraph {
	vi cid, dist, top, pos; vector<vi> cyc;
	FuncGraph(const vi& f) {
		int n = sz(f); vi vis(n, -1);
		cid = top = pos = vis; dist.assign(n, 0);
		rep(s,0,n) if (vis[s] < 0) {
			vi path; int u = s;
			while (vis[u] < 0) vis[u] = s, path.push_back(u), u = f[u];
			if (vis[u] == s) {
				int k = int(find(all(path), u) - path.begin());
				cyc.emplace_back(path.begin() + k, path.end());
				rep(j,0,sz(cyc.back())) {
					int v = cyc.back()[j];
					cid[v] = sz(cyc) - 1, pos[v] = j, top[v] = v;
				}
				path.resize(k);
			}
			for (int j = sz(path); j--;) {
				int v = path[j], w = f[v];
				cid[v] = cid[w], top[v] = top[w], dist[v] = dist[w] + 1;
			}
		}
	}
	int kth(vector<vi>& tbl, int u, ll k) {
		if (k <= dist[u]) return jmp(tbl, u, (int)k);
		vi& c = cyc[cid[u]];
		return c[(pos[top[u]] + (k - dist[u])) % sz(c)];
	}
};
