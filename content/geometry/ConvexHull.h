/**
 * Author: Stjepan Glavina, chilli
 * Date: 2019-05-05
 * License: Unlicense
 * Source: https://github.com/stjepang/snippets/blob/master/convex_hull.cpp
 * Description:
\\\begin{minipage}{75mm}
Returns the convex hull of pts (Point<ll>, duplicates ok) in counter-clockwise
order, starting at the smallest (x, y) point. Points on the edge of the hull
between two other points are not part of the hull. All points equal gives
1 point; all points collinear gives the 2 endpoints.
\textbf{To keep collinear boundary points} (e.g.\ CSES 2195): change the pop to
\texttt{... < 0}, size \texttt{h} as \texttt{2*sz(pts)+1}, and if
\texttt{t == 2*sz(pts)-2} (all points collinear) return the sorted \texttt{pts} instead.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-6mm}
\includegraphics[width=\textwidth]{content/geometry/ConvexHull}
\vspace{-6mm}
\end{minipage}
 * Usage: vector<P> h = convexHull(pts);
 * Time: O(n \log n)
 * Status: stress-tested, tested with kattis:convexhull
*/
#pragma once

#include "Point.h"

typedef Point<ll> P;
vector<P> convexHull(vector<P> pts) {
	if (sz(pts) <= 1) return pts;
	sort(all(pts));
	vector<P> h(sz(pts)+1);
	int s = 0, t = 0;
	for (int it = 2; it--; s = --t, reverse(all(pts)))
		for (P p : pts) {
			while (t >= s + 2 && h[t-2].cross(h[t-1], p) <= 0) t--;
			h[t++] = p;
		}
	return {h.begin(), h.begin() + t - (t == 2 && h[0] == h[1])};
}
