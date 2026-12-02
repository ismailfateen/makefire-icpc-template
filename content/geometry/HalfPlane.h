/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: cp-algorithms (half-plane intersection, sort + deque)
 * Description: Intersection of half-planes (Point<double>); each line \{s, e\},
 *  $s \neq e$, keeps the points to its LEFT (s.cross(e, p) $\ge 0$, tolerance heps).
 *  A box $[-B, B]^2$ (default B = 1e6) is added so the answer is always bounded:
 *  if the true region is unbounded, vertices lie on the box (choose B well above
 *  the coordinates; tested with B up to 1e6 and heps = 1e-9). Returns the ccw
 *  convex polygon, or an empty vector if the intersection is empty. A zero-area
 *  intersection (point/segment) may come back as empty or as a degenerate polygon
 *  with repeated points.
 * Usage: vector<Ln> h = {{P(0,0), P(1,0)}, ...}; // first one keeps y >= 0
 *  vector<P> poly = halfPlaneIntersection(h);
 * Time: O(n \log n)
 * Status: stress-tested against repeated polygonCut
 */
#pragma once

#include "Point.h"

typedef Point<double> P;
typedef array<P, 2> Ln;
const double heps = 1e-9;
P dir(Ln l) { return (l[1] - l[0]).unit(); }
P lineInter(Ln a, Ln b) {
	P d = a[1] - a[0], f = b[1] - b[0];
	return a[0] + d * ((b[0] - a[0]).cross(f) / d.cross(f));
}
bool outside(Ln l, P p) { return dir(l).cross(p - l[0]) < -heps; }
vector<P> halfPlaneIntersection(vector<Ln> h, double B = 1e6) {
	P box[4] = {P(B, B), P(-B, B), P(-B, -B), P(B, -B)};
	rep(i,0,4) h.push_back({box[i], box[(i + 1) % 4]});
	sort(all(h), [](Ln a, Ln b) { return dir(a).angle() < dir(b).angle(); });
	vector<Ln> g; // keep only the tightest of same-direction lines
	for (Ln& l : h)
		if (sz(g) && dir(g.back()).cross(dir(l)) < heps && dir(g.back()).dot(dir(l)) > 0) {
			if (!outside(g.back(), l[0])) g.back() = l;
		} else g.push_back(l);
	deque<Ln> dq;
	for (Ln& l : g) {
		while (sz(dq) > 1 && outside(l, lineInter(dq.back(), dq[sz(dq) - 2]))) dq.pop_back();
		while (sz(dq) > 1 && outside(l, lineInter(dq[0], dq[1]))) dq.pop_front();
		if (sz(dq) && dir(dq.back()).cross(dir(l)) < heps) return {}; // turn >= pi
		dq.push_back(l);
	}
	while (sz(dq) > 2 && outside(dq[0], lineInter(dq.back(), dq[sz(dq) - 2]))) dq.pop_back();
	while (sz(dq) > 2 && outside(dq.back(), lineInter(dq[0], dq[1]))) dq.pop_front();
	vector<P> res;
	rep(i,0,sz(dq)) {
		Ln a = dq[i], b = dq[(i + 1) % sz(dq)];
		if (sz(dq) < 3 || dir(a).cross(dir(b)) < heps) return {};
		res.push_back(lineInter(a, b));
	}
	return res;
}