/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: Shortest distance between the closed segments a-b and c-d
 *  in 2D: 0 if they intersect (crossing, touching endpoints, collinear
 *  overlap), else the min of the 4 endpoint-to-segment distances.
 *  Zero-length segments (a == b) are fine. Works for Point<double> and
 *  Point<ll>; with Point<ll> ($|coords| \le 10^9$) all predicates are
 *  exact, so the result is 0 iff they intersect, and otherwise has
 *  relative error $\approx 10^{-15}$. With doubles, nearly collinear
 *  disjoint segments are handled right (segInter on doubles can wrongly
 *  report a crossing there). ptSegDist(s, e, p) = distance from p to
 *  segment s-e, like segDist (SegmentDistance.h) but templated.
 *  For 3D segments use segSegDist3 (Geometry3D.h).
 * Usage: double d = segSegDist(P(0,0), P(2,0), P(1,1), P(1,5)); // 1
 *  bool meet = segSegDist(a, b, c, d) == 0; // exact for Point<ll>
 * Time: O(1)
 * Status: exhaustive $[-2,2]^8$ vs segInter + nested ternary; 1.7e6
 *  Point<ll> cases to $10^9$ (touching, collinear, zero-length) vs int128
 *  (rel err $4\cdot10^{-16}$); 1e6 double cases vs nested ternary, dense
 *  grid, segDist (rel err $3\cdot10^{-14}$)
 */
#pragma once

#include "Point.h"

template<class Q> double ptSegDist(Q s, Q e, Q p) {
	if (s == e || (p - s).dot(e - s) <= 0) return (p - s).dist();
	if ((p - e).dot(s - e) <= 0) return (p - e).dist();
	return abs((double)s.cross(e, p)) / (e - s).dist();
}
template<class Q> double segSegDist(Q a, Q b, Q c, Q d) {
	double r = min({ptSegDist(a, b, c), ptSegDist(a, b, d),
		ptSegDist(c, d, a), ptSegDist(c, d, b)});
	auto oa = c.cross(d, a), ob = c.cross(d, b);
	if (sgn(oa) * sgn(ob) < 0 &&
			sgn(a.cross(b, c)) * sgn(a.cross(b, d)) < 0) { // cross
		if constexpr (is_integral_v<decltype(oa)>) return 0;
		// doubles: signs may be noise, so check the crossing point
		else r = min(r, ptSegDist(c, d, a + (b-a) * (oa / (oa-ob))));
	}
	return r;
}
