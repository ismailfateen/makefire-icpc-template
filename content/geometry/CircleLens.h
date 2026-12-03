/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (circular segment formula)
 * Description: Area of intersection of the disks (a, r1) and (b, r2),
 *  Point<double>, radii $\ge 0$. All cases: disjoint or externally tangent
 *  gives 0; one inside the other (incl. internal tangency, concentric,
 *  identical circles) gives $\pi \min(r1,r2)^2$.
 *  Helpers (t = central angle in radians, $0 \le t \le 2\pi$):
 *  sectorArea(r, t) = $r^2 t/2$; segArea(r, t) = $r^2(t - \sin t)/2$ is
 *  the area between the chord and its arc; capArea(r, h) = area of the part
 *  of the disk beyond a chord at signed distance h from the center
 *  ($h=0$: half disk, $h<0$: more than half, $|h| \ge r$ is clamped).
 *  For 3 or more disks use circleCover (CircleUnion.h).
 * Usage: double A = lensArea(P(0, 0), 2, P(3, 0), 2);
 *  double u = M_PI*(r1*r1 + r2*r2) - lensArea(a, r1, b, r2); // union
 * Time: O(1)
 * Status: vs circleCover ($a_2$ and $A_1+A_2-$union, 1.2e6 cases incl.
 *  tangent, nested, identical, r=0; rel err $10^{-13}$), numeric
 *  integration (2e4 cases, $10^{-11}$), Monte Carlo, helper identities
 */
#pragma once

#include "Point.h"

typedef Point<double> P;
double sectorArea(double r, double t) { return r*r*t/2; }
double segArea(double r, double t) { return r*r*(t - sin(t))/2; }
double capArea(double r, double h) {
	if (r <= 0) return 0;
	h = clamp(h, -r, r);
	return r*r*acos(h/r) - h*sqrt(r*r - h*h);
}
double lensArea(P a, double r1, P b, double r2) {
	double d = (b - a).dist();
	if (d >= r1 + r2) return 0;
	if (d <= abs(r1 - r2)) return M_PI * pow(min(r1, r2), 2);
	double x = (d*d + r1*r1 - r2*r2) / (2*d); // a to chord
	return capArea(r1, x) + capArea(r2, d - x);
}
