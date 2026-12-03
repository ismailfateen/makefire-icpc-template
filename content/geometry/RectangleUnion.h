/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (sweep line + cover-count segment tree)
 * Description: Area and perimeter of the union of $n$ axis-aligned
 *  rectangles \{x1, y1, x2, y2\} with $x1 < x2$, $y1 < y2$.
 *  rectUnion(v) returns \{area, perimeter\}; v may be empty.
 *  Holes count towards the perimeter. Touching rectangles merge
 *  (a shared edge is not boundary). Exact with ll for
 *  $|coords| \le 10^9$ (area $\le 4 \cdot 10^{18}$).
 *  rectSweep(v) alone gives \{area, total length of vertical boundary\}.
 * Usage: vector<Rect> v = {{0,0,2,2}, {1,1,3,3}};
 *  auto [area, per] = rectUnion(v); // 7, 12
 * Time: $O(n \log n)$; n = 2e5 random 1e9 coords: 0.6 s
 * Status: vs unit-grid brute (2e5 cases: touching, nested, dup,
 *  holes, n=1) and compressed brute with 1e9 coords (2e4 cases)
 */
#pragma once

typedef array<ll, 4> Rect; // x1, y1, x2, y2
struct Cover { // len[1] = covered length of y-axis
	vector<ll> y, len, c;
	Cover(vector<ll> y) : y(y), len(4*sz(y)), c(4*sz(y)) {}
	void upd(ll l, ll r, ll t, int x, int lo, int hi) {
		if (r <= y[lo] || y[hi] <= l) return;
		if (l <= y[lo] && y[hi] <= r) c[x] += t;
		else {
			int m = (lo + hi) / 2;
			upd(l, r, t, 2*x, lo, m), upd(l, r, t, 2*x+1, m, hi);
		}
		len[x] = c[x] ? y[hi] - y[lo] :
			hi - lo > 1 ? len[2*x] + len[2*x+1] : 0;
	}
};
pair<ll, ll> rectSweep(vector<Rect>& v) {
	if (v.empty()) return {0, 0};
	vector<ll> ys; vector<Rect> ev;
	for (auto [a, b, c, d] : v) {
		ys.push_back(b), ys.push_back(d);
		ev.push_back({a, -1, b, d}); // -1: open before close
		ev.push_back({c, 1, b, d});
	}
	sort(all(ys)), sort(all(ev));
	ys.erase(unique(all(ys)), ys.end());
	Cover t(ys);
	ll area = 0, per = 0, px = ev[0][0];
	for (auto [x, s, b, d] : ev) {
		ll old = t.len[1];
		area += old * (x - px), px = x;
		t.upd(b, d, -s, 1, 0, sz(ys) - 1);
		per += abs(t.len[1] - old);
	}
	return {area, per};
}
pair<ll, ll> rectUnion(vector<Rect> v) {
	auto [area, per] = rectSweep(v);
	for (auto& [a, b, c, d] : v) swap(a, b), swap(c, d);
	return {area, per + rectSweep(v).second};
}
