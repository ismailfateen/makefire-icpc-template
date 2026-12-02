/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Green's theorem over boundary arcs (folklore)
 * Description: For n disks (center c[i], radius r[i] >= 0) returns a vector a of
 *  size n+1 where a[k] (k >= 1) is the area covered by at least k disks.
 *  Union area = a[1], intersection of all = a[n], exactly k = a[k] - a[k+1].
 *  An arc of circle i inside exactly m other disks bounds the region of
 *  coverage $\ge m+1$, so it adds $(r^2 \Delta\theta + c \times (q - p))/2$ to a[m+1].
 *  Duplicate circles are fine. Uses absolute eps 1e-9.
 * Usage: vector<double> a = circleCover(cs, rs); // a[1] = union
 * Time: O(n^2 \log n)
 * Status: stress-tested against numeric integration
 */
#pragma once

#include "Point.h"

typedef Point<double> P;
vector<double> circleCover(vector<P>& c, vector<double>& r) {
	const double eps = 1e-9; int n = sz(c);
	vector<double> a(n + 1);
	rep(i,0,n) {
		vector<pair<double, int>> ev = {{-M_PI, 0}, {M_PI, 0}};
		int cur = 0;
		rep(j,0,n) if (j != i) {
			double d = (c[j] - c[i]).dist();
			if (d < eps && abs(r[i] - r[j]) < eps) cur += j < i;
			else if (d + r[i] < r[j] + eps) cur++;
			else if (d + r[j] > r[i] + eps &&
					d < r[i] + r[j] - eps) {
				double m = (c[j] - c[i]).angle(), w = acos(clamp(
					(r[i]*r[i] + d*d - r[j]*r[j]) / (2*r[i]*d), -1., 1.));
				double s = m - w, e = m + w;
				if (s < -M_PI) s += 2 * M_PI, e += 2 * M_PI;
				if (e > M_PI) e -= 2 * M_PI, cur++;
				ev.push_back({s, 1}), ev.push_back({e, -1});
			}
		}
		sort(all(ev));
		rep(k,1,sz(ev)) {
			cur += ev[k - 1].second;
			double s = ev[k - 1].first, e = ev[k].first;
			P u(cos(s), sin(s)), v(cos(e), sin(e));
			a[cur + 1] += (r[i] * r[i] * (e - s) +
				c[i].cross(v - u) * r[i]) / 2;
		}
	}
	return a;
}
