/**
 * Author: Mattias de Zalenski
 * Date: Unknown
 * Source: Geometry in C
 * Description: Computes the Delaunay triangulation of ps: calls trifun(i, j, k) for
 *  each triangle (0-based indices into ps, ccw order). Each circumcircle contains
 *  none of the input points. Fewer than 3 points gives no triangles.
 *  If any three points are collinear or any four are on the same circle (or there
 *  are duplicates), behavior is undefined.
 * Usage: delaunay(pts, [\&](int i, int j, int k) { t.push_back({i, j, k}); });
 * Time: O(n^2)
 * Status: stress-tested
 */
#pragma once

#include "Point.h"
#include "3dHull.h"

template<class P, class F>
void delaunay(vector<P>& ps, F trifun) {
	if (sz(ps) == 3) { int d = (ps[0].cross(ps[1], ps[2]) < 0);
		trifun(0,1+d,2-d); }
	vector<P3> p3;
	for (P p : ps) p3.emplace_back(p.x, p.y, p.dist2());
	if (sz(ps) > 3) for(auto t:hull3d(p3)) if ((p3[t.b]-p3[t.a]).
			cross(p3[t.c]-p3[t.a]).dot(P3(0,0,1)) < 0)
		trifun(t.a, t.c, t.b);
}
