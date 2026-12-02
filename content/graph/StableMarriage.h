/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Gale-Shapley
 * Description: Stable matching between n proposers and n receivers.
 *  a[i] = proposer i's preference list of receivers (best first, all n),
 *  b[j] = receiver j's preference list of proposers. Returns m where
 *  proposer i gets receiver m[i]. The result is the best stable matching
 *  for every proposer (and the worst for every receiver).
 * Usage: vi m = stableMarriage(a, b);
 * Time: O(n^2)
 * Status: stress-tested against brute force
 */
#pragma once

vi stableMarriage(vector<vi>& a, vector<vi>& b) {
	int n = sz(a);
	vector<vi> r(n, vi(n)); vi w(n, -1), q(n), m(n);
	rep(j,0,n) rep(k,0,n) r[j][b[j][k]] = k;
	rep(i,0,n) for (int x = i; x >= 0;) {
		int j = a[x][q[x]++];
		if (w[j] < 0 || r[j][x] < r[j][w[j]]) swap(x, w[j]);
	}
	rep(j,0,n) m[w[j]] = j;
	return m;
}
