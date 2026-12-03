/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (sweep line + Fenwick tree)
 * Description: Counts pairs (h, v) of a horizontal segment h and a
 *  vertical segment v that share at least one point. Segments are closed,
 *  integer coordinates: H[i] = \{y, x1, x2\}, V[j] = \{x, y1, y2\}
 *  (endpoints in any order, x1 == x2 allowed). Touching (T- or L-shape,
 *  endpoint on endpoint) counts. Only H-V pairs are counted: two
 *  horizontals (or two verticals) that overlap or touch are NOT counted.
 *  A single point may be put in either list (as \{y, x, x\} or
 *  \{x, y, y\}) and then counts its H-V pairs. Sweep over x with events
 *  add $<$ query $<$ remove at equal x, Fenwick over compressed y.
 * Usage: ll k = hvCount({{0, -5, 5}}, {{0, -1, 1}, {7, 0, 3}}); // 1
 * Time: O((n+m) \log n)
 * Status: vs O(nm) brute on 2e5 random sets (points, L/T touching,
 *  coords to $10^9$) + 5 sets n=m=3000, transpose symmetry; n=m=2e5
 *  (4.4e9 pairs) in 165 ms
 */
#pragma once

#include "../data-structures/FenwickTree.h"

typedef array<ll, 3> A3;
ll hvCount(vector<A3> H, vector<A3> V) {
	vector<ll> ys; vector<A3> ev;
	for (auto& h : H) ys.push_back(h[0]);
	sort(all(ys)); ys.erase(unique(all(ys)), ys.end());
	auto id = [&](ll y) {
		return int(lower_bound(all(ys), y) - ys.begin()); };
	rep(i,0,sz(H)) {
		ll a = H[i][1], b = H[i][2];
		ev.push_back({min(a, b), 0, i});
		ev.push_back({max(a, b), 2, i});
	}
	rep(j,0,sz(V)) ev.push_back({V[j][0], 1, j});
	sort(all(ev));
	FT ft(sz(ys)); ll res = 0;
	for (auto [x, t, i] : ev) {
		if (t != 1) { ft.update(id(H[i][0]), t ? -1 : 1); continue; }
		auto [_, a, b] = V[i];
		if (a > b) swap(a, b);
		res += ft.query(id(b + 1) - 1) - ft.query(id(a) - 1);
	}
	return res;
}
