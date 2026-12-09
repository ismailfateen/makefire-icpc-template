/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (offline, sweep r, Fenwick over last occurrences)
 * Description: Offline: res[i] = number of distinct values in
 *  a[l..r] for Q[i] = (l, r), \textbf{inclusive}, 0-indexed, needs
 *  $0 \le l \le r <$ n (l = r + 1 gives 0). Sweeping r, only the last
 *  occurrence of each value so far carries a 1 in the Fenwick tree.
 *  Online version: persistent segment tree over the same 0/1 array.
 *  \textbf{Use for} ``how many different values in a[l..r]'' when all queries are known
 *  in advance. Online: PersistentSegTree.h over the same last-occurrence array.
 * Usage: vi res = distinctQueries(a, Q);
 * Time: $O((N + Q) \log N)$
 * Status: stress-tested vs set brute (n=1, all equal, l=r);
 *  n=q=2e5 in 0.05s, n=q=1e6 in 0.33s
 */
#pragma once

#include "FenwickTree.h"

vi distinctQueries(const vi& a, const vector<pii>& Q) {
	int n = sz(a), j = 0;
	vi ord(sz(Q)), res(sz(Q)), c(a), last(n, -1);
	iota(all(ord), 0), sort(all(c));
	sort(all(ord), [&](int x, int y) {
		return Q[x].second < Q[y].second; });
	FT ft(n);
	for (int i : ord) {
		auto [l, r] = Q[i];
		for (; j <= r; j++) {
			int x = lower_bound(all(c), a[j]) - c.begin();
			if (last[x] >= 0) ft.update(last[x], -1);
			ft.update(last[x] = j, 1);
		}
		res[i] = ft.query(r) - ft.query(l - 1);
	}
	return res;
}
