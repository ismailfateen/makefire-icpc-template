/**
 * Author: Simon Lindholm
 * Date: 2015-09-01
 * License: CC0
 * Description: Intersection points of circle (a, r1) and circle (b, r2), with
 *  Point<double>. Returns false if they don't intersect or are concentric
 *  (a == b; identical circles fail the assert). Otherwise sets *out = \{p, q\}
 *  with p left of a$\to$b and q right of it; p == q if tangent (up to rounding).
 * Usage: pair<P, P> o; if (circleInter(a, b, r1, r2, \&o)) ...
 * Status: stress-tested
 */
#pragma once

#include "Point.h"

typedef Point<double> P;
bool circleInter(P a,P b,double r1,double r2,pair<P, P>* out) {
	if (a == b) { assert(r1 != r2); return false; }
	P vec = b - a;
	double d2 = vec.dist2(), sum = r1+r2, dif = r1-r2,
	       p = (d2 + r1*r1 - r2*r2)/(d2*2), h2 = r1*r1 - p*p*d2;
	if (sum*sum < d2 || dif*dif > d2) return false;
	P mid = a + vec*p, per = vec.perp() * sqrt(fmax(0, h2) / d2);
	*out = {mid + per, mid - per};
	return true;
}
