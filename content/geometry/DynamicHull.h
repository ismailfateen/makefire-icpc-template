/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (CF 70D)
 * Description: Online convex hull of inserted points (Point<ll>,
 *  |coords| <= 1e9, duplicates/collinear ok). add(p) inserts p;
 *  inside(p) = p is inside or on the boundary of the hull (false
 *  while empty). Upper hull and (mirrored) lower hull are kept as
 *  maps x -> y holding only strict vertices; all hull vertices
 *  are the union of up.h and lo.h (lo stores y negated).
 * Usage: DynamicHull H; H.add(P(0, 0)); bool b = H.inside(P(1, 2));
 * Time: amortized O(\log n) per operation
 * Status: stress-tested vs ConvexHull + PointInsideHull after every
 *  insert (small grids, collinear, duplicates) incl. vertex sets;
 *  2e5 inserts + 2e5 queries 0.1s (85k hull vertices)
 */
#pragma once

#include "Point.h"

typedef Point<ll> P;
struct DynamicHull {
	struct Half { // upper hull
		map<ll, ll> h; typedef map<ll, ll>::iterator I;
		P g(I i) { return P(i->first, i->second); }
		bool in(P p) { // on or below the chain
			auto r = h.lower_bound(p.x);
			if (r == h.end()) return 0;
			if (r->first == p.x) return p.y <= r->second;
			if (r == h.begin()) return 0;
			return g(prev(r)).cross(g(r), p) <= 0;
		}
		void add(P p) {
			if (in(p)) return;
			h[p.x] = p.y; I i = h.find(p.x), a, b;
			while ((a = next(i)) != h.end() && (b = next(a)) !=
					h.end() && p.cross(g(a), g(b)) >= 0) h.erase(a);
			while (i != h.begin() && (a = prev(i)) != h.begin()
					&& g(b = prev(a)).cross(g(a), p) >= 0) h.erase(a);
		}
	} up, lo;
	void add(P p) { up.add(p), lo.add(P(p.x, -p.y)); }
	bool inside(P p) { return up.in(p) && lo.in(P(p.x, -p.y)); }
};
