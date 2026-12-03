/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: barycentric formulas (folklore)
 * Description: Triangle centers for Point<double>, any orientation
 *  (A, B, C must not be collinear, else nan/inf). Side lengths
 *  $a=|BC|, b=|CA|, c=|AB|$. centroid = $(A+B+C)/3$;
 *  inCenter = $(aA+bB+cC)/(a+b+c)$, inRadius = $2S/(a+b+c)$;
 *  exCenter(A, B, C) = center of the excircle opposite A,
 *  $(-aA+bB+cC)/(-a+b+c)$, exRadius = $2S/(-a+b+c)$ (rotate the
 *  arguments for the other two); orthoCenter = $A+B+C-2O$.
 *  Circumcenter O and circumradius: ccCenter / ccRadius (circumcircle.h).
 *  Euler line: O, G, H collinear, $H-G = 2(G-O)$.
 *  inTri(a, b, c, p) is exact for Point<ll> ($|coords| \le 10^9$):
 *  1 strictly inside, 0 on the boundary, -1 outside. Any orientation;
 *  a degenerate (collinear/coincident) triangle has no inside: 0 if p is
 *  on it, else -1. Use inTri(...) >= 0 to count the boundary as inside.
 * Usage: P I = inCenter(A, B, C); double r = inRadius(A, B, C);
 *  int s = inTri(a, b, c, q); // Point<ll>: 1 in, 0 edge, -1 out
 * Time: O(1)
 * Status: inTri exhaustive on $[-1,2]^8$ + 1.9e6 cases to $10^9$
 *  (on-edge, collinear, coincident) vs int128 area brute; centers on
 *  9.7e5 triangles: equidistance + side tests, altitudes, independent
 *  orthocenter, Euler line, $1/r=\sum 1/r_a$; rel err $<2\cdot10^{-12}$
 */
#pragma once

#include "Point.h"
#include "OnSegment.h"
#include "circumcircle.h"

typedef Point<double> P;
P centroid(P A, P B, P C) { return (A + B + C) / 3; }
P orthoCenter(P A, P B, P C) {
	return A + B + C - ccCenter(A, B, C) * 2; }
P exCenter(P A, P B, P C) { // excircle opposite A
	double a = (B-C).dist(), b = (C-A).dist(), c = (A-B).dist();
	return (B*b + C*c - A*a) / (b + c - a);
}
double exRadius(P A, P B, P C) {
	double a = (B-C).dist(), b = (C-A).dist(), c = (A-B).dist();
	return abs(A.cross(B, C)) / (b + c - a);
}
P inCenter(P A, P B, P C) {
	double a = (B-C).dist(), b = (C-A).dist(), c = (A-B).dist();
	return (A*a + B*b + C*c) / (a + b + c);
}
double inRadius(P A, P B, P C) {
	return abs(A.cross(B, C)) /
		((B-C).dist() + (C-A).dist() + (A-B).dist());
}
template<class Q> int inTri(Q a, Q b, Q c, Q p) {
	if (a.cross(b, c) == 0) return onSegment(a, b, p) ||
		onSegment(b, c, p) || onSegment(c, a, p) ? 0 : -1;
	int s1 = sgn(a.cross(b, p)), s2 = sgn(b.cross(c, p)),
	    s3 = sgn(c.cross(a, p));
	if (min({s1, s2, s3}) < 0 && max({s1, s2, s3}) > 0) return -1;
	return s1 && s2 && s3;
}
