/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Shamos-Hoey sweep, cp-algorithms (search for a pair of intersecting segments)
 * Description: Given n closed segments with integer endpoints, returns the
 *  indices \{i, j\} of some pair of segments that share a point (crossing,
 *  touching, overlapping, duplicates and point segments all count), or
 *  \{-1, -1\} if all segments are pairwise disjoint. Exact; coordinates up to
 *  $10^9$ in absolute value. Segment endpoints may be given in any order.
 * Usage: pii pr = anyInter(segs); // segs[k] = {P(x1,y1), P(x2,y2)}
 * Time: O(n \log n)
 * Status: stress-tested against O(n^2) brute force
 */
#pragma once

#include "Point.h"
#include "OnSegment.h"

typedef Point<ll> P;
pii anyInter(vector<pair<P, P>> s) {
	int n = sz(s);
	vector<array<ll, 3>> ev;
	rep(i,0,n) {
		auto& [a, b] = s[i];
		if (b < a) swap(a, b);
		ev.push_back({a.x, 0, i}), ev.push_back({b.x, 1, i});
	}
	sort(all(ev));
	auto side = [&](int a, int b) { // where b's start is wrt a
		P u = s[a].first, v = s[a].second, p = s[b].first;
		return u.x == v.x ? sgn(p.y - u.y) : sgn(u.cross(v, p));
	};
	auto cmp = [&](int a, int b) {
		return s[b].first.x >= s[a].first.x ? side(a, b) > 0
			: side(b, a) < 0;
	};
	auto hit = [&](int i, int j) {
		auto [a, b] = s[i]; auto [c, d] = s[j];
		if (sgn(a.cross(b, c)) * sgn(a.cross(b, d)) < 0 &&
				sgn(c.cross(d, a)) * sgn(c.cross(d, b)) < 0)
			return true;
		return onSegment(a, b, c) || onSegment(a, b, d) ||
			onSegment(c, d, a) || onSegment(c, d, b);
	};
	set<int, decltype(cmp)> t(cmp);
	vector<decltype(t)::iterator> w(n);
	for (auto [x, e, ii] : ev) {
		int i = (int)ii;
		if (!e) {
			auto nx = t.lower_bound(i);
			if (nx != t.end() && hit(*nx, i)) return {*nx, i};
			if (nx != t.begin() && hit(*prev(nx), i))
				return {*prev(nx), i};
			w[i] = t.insert(nx, i);
		} else {
			auto it = w[i], nx = next(it);
			if (it != t.begin() && nx != t.end() &&
					hit(*prev(it), *nx)) return {*prev(it), *nx};
			t.erase(it);
		}
	}
	return {-1, -1};
}
