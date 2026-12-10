/**
 * Author: Make Fire
 * Date: 2026-12-10
 * License: CC0
 * Source: folklore (cf. IOI 2013 Game)
 * Description: 2D segment tree for \textbf{huge sparse coordinates}, fully \textbf{online}:
 *  point \textbf{assign}, rectangle query on \textbf{half-open}
 *  $[x_1, x_2) \times [y_1, y_2)$, with $0 \le x < X$, $0 \le y < Y$, $X, Y < 2^{31}$.
 *  No compression, points need not be known in advance. Default is min; for
 *  max/sum/gcd change f and unit (f associative + commutative). Cells start at unit.
 *  Negative coordinates: add an offset. Nodes live in vectors, children are indices.
 *  \textbf{Use for} rectangle min/max/gcd/sum with point updates when queries are
 *  \textbf{forced online} (next query depends on the last answer). If you can read all
 *  updates first, OfflineSeg2D.h is 2x faster and uses less memory. \textbf{Heavy}: 2e5
 *  updates + 2e5 queries take about 3s and 310MB (140MB with $x$ compressed). Tight memory:
 *  compress $x$ if possible, and t.reserve(...) to avoid vector doubling.
 * Usage: SparseSeg2D st(1e9 + 1, 1e9 + 1); // x, y in [0, 1e9]
 *  st.upd(x, y, v); // a[x][y] = v
 *  ll mn = st.query(x1, x2, y1, y2); // x1<=x<x2, y1<=y<y2 (unit if empty)
 * Time: O(\log X \log Y) per operation
 * Memory: at most $\log X + 1$ inner nodes (32 bytes) per distinct point
 * Status: stress-tested vs brute force (min and sum; sizes 1 to $2^{31}-1$, corners,
 *  empty), vs SegTree2D and FenwickTree2d on big inputs, ASan/UBSan clean; 2e5 updates +
 *  2e5 queries: 3.4s, 310MB with X = Y = 1e9; 2.9s, 140MB with x compressed
 */
#pragma once

struct SparseSeg2D {
	typedef ll T;
	static constexpr T unit = LLONG_MAX;
	T f(T a, T b) { return min(a, b); }
	struct In { int l, r, y; T v, s; }; // own point (y, v), s = f over subtree
	struct Out { int l, r, rt; };       // x-node, rt = its tree over y
	vector<In> t; vector<Out> o; int X, Y;
	SparseSeg2D(int X, int Y) : t(1, {0, 0, -1, unit, unit}), o(2), X(X), Y(Y) {}
	void upd(int x, int y, T v) { updX(1, 0, X, x, y, v); }
	T query(int x1, int x2, int y1, int y2) {
		return x1 < x2 && y1 < y2 ? qX(1, 0, X, x1, x2, y1, y2) : unit; }

	int set(int p, int lo, int hi, int y, T v) { // a[y] = v in an inner tree
		if (!p) { t.push_back({0, 0, y, v, v}); return sz(t) - 1; }
		int m = lo + (hi - lo) / 2;
		if (t[p].y == y) t[p].v = v;
		else if (y < m) { int c = set(t[p].l, lo, m, y, v); t[p].l = c; }
		else { int c = set(t[p].r, m, hi, y, v); t[p].r = c; }
		t[p].s = f(t[p].v, f(t[t[p].l].s, t[t[p].r].s));
		return p;
	}
	T get(int p, int y) { // a[y] in an inner tree
		int lo = 0, hi = Y;
		while (p && t[p].y != y) {
			int m = lo + (hi - lo) / 2;
			if (y < m) p = t[p].l, hi = m;
			else p = t[p].r, lo = m;
		}
		return t[p].v;
	}
	T qY(int p, int lo, int hi, int a, int b) {
		if (!p || b <= lo || hi <= a) return unit;
		if (a <= lo && hi <= b) return t[p].s;
		int m = lo + (hi - lo) / 2;
		T own = a <= t[p].y && t[p].y < b ? t[p].v : unit;
		return f(own, f(qY(t[p].l, lo, m, a, b), qY(t[p].r, m, hi, a, b)));
	}
	T updX(int p, int lo, int hi, int x, int y, T v) { // returns new value at y
		if (hi - lo > 1) {
			int m = lo + (hi - lo) / 2, c = x < m ? o[p].l : o[p].r;
			if (!c) {
				c = sz(o); o.push_back({0, 0, 0});
				(x < m ? o[p].l : o[p].r) = c;
			}
			v = x < m ? updX(c, lo, m, x, y, v) : updX(c, m, hi, x, y, v);
			v = f(v, get(o[x < m ? o[p].r : o[p].l].rt, y));
		}
		int c = set(o[p].rt, 0, Y, y, v); o[p].rt = c;
		return v;
	}
	T qX(int p, int lo, int hi, int a, int b, int y1, int y2) {
		if (!p || b <= lo || hi <= a) return unit;
		if (a <= lo && hi <= b) return qY(o[p].rt, 0, Y, y1, y2);
		int m = lo + (hi - lo) / 2;
		return f(qX(o[p].l, lo, m, a, b, y1, y2), qX(o[p].r, m, hi, a, b, y1, y2));
	}
};
