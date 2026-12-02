/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: https://cp-algorithms.com/graph/pruefer_code.html
 * Description: Bijection between labeled trees on nodes $0 \dots n-1$
 *  ($n \ge 2$) and sequences of length $n-2$ over $0 \dots n-1$ (so there
 *  are $n^{n-2}$ trees; node v appears deg(v)$-1$ times). pruferCode takes an
 *  adjacency list and repeatedly removes the smallest leaf, writing down its
 *  neighbour. pruferDecode returns the $n-1$ edges of the tree.
 * Usage: vi c = pruferCode(g); vector<pii> e = pruferDecode(c);
 * Time: O(n)
 * Status: stress-tested against brute force
 */
#pragma once

vi pruferCode(vector<vi>& g) {
	int n = sz(g), j = 0;
	vi par(n, -1), deg(n), q = {n - 1}, c;
	rep(i,0,n) deg[i] = sz(g[i]);
	rep(i,0,sz(q)) for (int v : g[q[i]])
		if (v != par[q[i]]) par[v] = q[i], q.push_back(v);
	while (deg[j] != 1) j++;
	for (int x = j; sz(c) < n - 2;) {
		int v = par[x]; c.push_back(v);
		if (--deg[v] == 1 && v < j) x = v;
		else { while (deg[++j] != 1); x = j; }
	}
	return c;
}

vector<pii> pruferDecode(vi& c) {
	int n = sz(c) + 2, j = 0;
	vi deg(n, 1); vector<pii> e;
	for (int v : c) deg[v]++;
	while (deg[j] != 1) j++;
	int x = j;
	for (int v : c) {
		e.push_back({x, v});
		if (--deg[v] == 1 && v < j) x = v;
		else { while (deg[++j] != 1); x = j; }
	}
	e.push_back({x, n - 1});
	return e;
}
