/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Maximum number of points of p (Point<double>) that a closed circle
 *  of radius r can cover (0 if p is empty). Points at distance up to r+eps count
 *  (eps = 1e-9); duplicates are fine. Some optimal circle has a point on its
 *  boundary: for each point i, sweep the angle of the center around i; point j is
 *  covered for an arc of half-width acos(d/2r).
 * Usage: int best = maxCircleCover(pts, 2.5);
 * Time: O(n^2 \log n)
 * Status: stress-tested against brute force over circles through pairs of points
 */
#pragma once

#include "Point.h"

typedef Point<double> P;
int maxCircleCover(vector<P>& p, double r) {
	const double eps = 1e-9; int best = min(sz(p), 1);
	rep(i,0,sz(p)) {
		vector<pair<double, int>> ev; int cur = 0;
		rep(j,0,sz(p)) {
			double d = (p[j] - p[i]).dist();
			if (d < eps) { cur++; continue; }
			if (d > 2 * r + eps) continue;
			double a = (p[j] - p[i]).angle(), b = acos(min(1.0, d / (2 * r)));
			double s = a - b - eps, e = a + b + eps;
			if (s < -M_PI) s += 2 * M_PI, e += 2 * M_PI;
			ev.push_back({s, -1}), ev.push_back({e, 1});
			if (e > M_PI) ev.push_back({-M_PI - 1, -1}), ev.push_back({e - 2 * M_PI, 1});
		}
		sort(all(ev)); best = max(best, cur);
		for (auto& x : ev) best = max(best, cur -= x.second);
	}
	return best;
}
