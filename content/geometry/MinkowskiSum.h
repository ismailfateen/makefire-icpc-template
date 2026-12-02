/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: https://cp-algorithms.com/geometry/minkowski.html
 * Description: Minkowski sum $\{a + b : a \in A, b \in B\}$ of two nonempty convex
 *  polygons (Point<ll>) given in ccw order without collinear points (e.g. from
 *  convexHull). Result is ccw, strictly convex. Distance between convex A and B:
 *  0 if A + (-B) contains the origin, else distance from the origin to its boundary.
 * Usage: vector<P> s = minkowski(A, B);
 * Time: O(N + M)
 * Status: stress-tested against convexHull of all sums
 */
#pragma once

#include "Point.h"

typedef Point<ll> P;
vector<P> minkowski(vector<P> a, vector<P> b) {
	auto fix = [](vector<P>& v) {
		rotate(v.begin(), min_element(all(v), [](P p, P q) {
			return tie(p.y, p.x) < tie(q.y, q.x); }), v.end());
		v.push_back(v[0]), v.push_back(v[1]);
	};
	fix(a), fix(b);
	vector<P> r;
	int i = 0, j = 0, n = sz(a) - 2, m = sz(b) - 2;
	while (i < n || j < m) {
		r.push_back(a[i] + b[j]);
		auto c = (a[i + 1] - a[i]).cross(b[j + 1] - b[j]);
		if (c >= 0 && i < n) i++;
		if (c <= 0 && j < m) j++;
	}
	return r;
}
