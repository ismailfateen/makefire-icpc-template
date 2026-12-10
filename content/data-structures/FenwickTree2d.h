/**
 * Author: Simon Lindholm
 * Date: 2017-05-11
 * License: CC0
 * Source: folklore
 * Description: Offline 2D Fenwick tree, $0 \le x <$ limx, any int y. All points
 *  to be updated must be known in advance: call fakeUpdate(x, y) for each, then
 *  init(). update(x, y, d): a[x][y] += d. query(X, Y) = sum of a[x][y] over
 *  $x < X$, $y < Y$ (\textbf{exclusive}, $X \le$ limx).
 *  \textbf{Use for} 2D point add + rectangle sum with \textbf{big sparse coordinates}
 *  (BIT whose nodes store compressed y's; x must be compressed to $[0, limx)$, y can be
 *  any int). Rectangle $[x_1, x_2) \times [y_1, y_2)$ = q(x2,y2) - q(x1,y2) - q(x2,y1)
 *  + q(x1,y1). Offline 2D dominance counting. Only invertible ops (sum, xor);
 *  min/max/gcd: OfflineSeg2D.h. Small
 *  dense grid: SegTree2D.h.
 * Usage: FT2 ft(n); ft.fakeUpdate(x, y); ...; ft.init(); ft.update(x, y, 1);
 *  ll s = ft.query(X, Y);
 * Time: $O(\log^2 N)$. (Use persistent segment trees for $O(\log N)$.)
 * Status: stress-tested (query fixed for the inclusive FenwickTree.h)
 */
#pragma once

#include "FenwickTree.h"

struct FT2 {
	vector<vi> ys; vector<FT> ft;
	FT2(int limx) : ys(limx) {}
	void fakeUpdate(int x, int y) {
		for (; x < sz(ys); x |= x + 1) ys[x].push_back(y);
	}
	void init() {
		for (vi& v : ys) sort(all(v)), ft.emplace_back(sz(v));
	}
	int ind(int x, int y) {
		return (int)(lower_bound(all(ys[x]), y) - ys[x].begin()); }
	void update(int x, int y, ll dif) {
		for (; x < sz(ys); x |= x + 1)
			ft[x].update(ind(x, y), dif);
	}
	ll query(int x, int y) {
		ll sum = 0;
		for (; x; x &= x - 1)
			sum += ft[x-1].query(ind(x-1, y) - 1);
		return sum;
	}
};
