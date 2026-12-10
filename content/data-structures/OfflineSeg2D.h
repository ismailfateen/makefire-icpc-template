/**
 * Author: Make Fire
 * Date: 2026-12-10
 * License: CC0
 * Source: folklore
 * Description: 2D segment tree for \textbf{huge sparse coordinates} (any int, also
 *  negative), when all updated points are \textbf{known in advance}. Point \textbf{assign},
 *  rectangle query on \textbf{half-open} $[x_1, x_2) \times [y_1, y_2)$, $x_1 \le x_2$,
 *  $y_1 \le y_2$. Pass raw coordinates, it compresses them itself. Default is min; for
 *  max/sum/gcd change f and unit (f associative + commutative). Cells start at unit.
 *  \textbf{Use for} rectangle min/max/gcd/sum with point updates and coordinates up to
 *  $10^9$: read all queries first, pass every update point. Forced online:
 *  SparseSeg2D.h (slower). Only sums: FenwickTree2d.h. Small dense grid: SegTree2D.h.
 * Usage: OfflineSeg2D st(pts); // vector<pii> of all (x, y) ever updated, repeats ok
 *  st.upd(x, y, v); // a[x][y] = v, (x, y) must be in pts
 *  ll mn = st.query(x1, x2, y1, y2); // query corners can be any ints
 * Time: O(\log^2 N) per operation, $N$ = number of points
 * Memory: O(N \log N)
 * Status: stress-tested vs brute force (min and sum; 1xN, Nx1, corners, empty), vs
 *  SegTree2D and FenwickTree2d on big inputs, ASan/UBSan clean; 2e5 updates + 2e5
 *  queries, coordinates up to 1e9: 1.5s, 116MB
 */
#pragma once

struct OfflineSeg2D {
	typedef ll T;
	static constexpr T unit = LLONG_MAX;
	T f(T a, T b) { return min(a, b); }
	int n; vi xs; vector<vi> ys; vector<vector<T>> t;
	OfflineSeg2D(vector<pii> p) { // every (x, y) that will ever be updated
		for (auto& [x, y] : p) xs.push_back(x), swap(x, y);
		sort(all(xs)); xs.erase(unique(all(xs)), xs.end());
		sort(all(p)); // by y
		n = sz(xs); ys.resize(2 * n); t.resize(2 * n);
		for (auto [y, x] : p)
			for (int i = id(xs, x) + n; i; i /= 2)
				if (ys[i].empty() || ys[i].back() != y) ys[i].push_back(y);
		rep(i, 0, 2 * n) t[i].assign(2 * sz(ys[i]), unit);
	}
	int id(vi& v, int x) { return int(lower_bound(all(v), x) - v.begin()); }
	T get(int i, int y) { // value at row y in x-node i
		int j = id(ys[i], y);
		return j < sz(ys[i]) && ys[i][j] == y ? t[i][j + sz(ys[i])] : unit;
	}
	void upd(int x, int y, T v) { // a[x][y] = v
		for (int i = id(xs, x) + n; i; i /= 2) {
			int j = id(ys[i], y) + sz(ys[i]);
			for (t[i][j] = v; j /= 2; ) t[i][j] = f(t[i][2 * j], t[i][2 * j + 1]);
			if (i > 1) v = f(v, get(i ^ 1, y)); // value for the parent
		}
	}
	T row(int i, int y1, int y2) { // x-node i, y1 <= y < y2
		T a = unit; int m = sz(ys[i]), l = id(ys[i], y1) + m, r = id(ys[i], y2) + m;
		for (; l < r; l /= 2, r /= 2) {
			if (l % 2) a = f(a, t[i][l++]);
			if (r % 2) a = f(a, t[i][--r]);
		}
		return a;
	}
	T query(int x1, int x2, int y1, int y2) { // x1 <= x < x2, y1 <= y < y2
		T a = unit; int l = id(xs, x1) + n, r = id(xs, x2) + n;
		for (; l < r; l /= 2, r /= 2) {
			if (l % 2) a = f(a, row(l++, y1, y2));
			if (r % 2) a = f(a, row(--r, y1, y2));
		}
		return a;
	}
};
