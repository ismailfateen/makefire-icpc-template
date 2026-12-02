/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: Counts integer solutions of $ax + by = c$ with
 *  $x \in [x_1, x_2]$, $y \in [y_1, y_2]$ (inclusive; any signs, $a = 0$ or
 *  $b = 0$ allowed, all values $|\cdot| \le 10^{18}$). If the count is
 *  positive, x, y are set to the solution in the box with the smallest x.
 *  All solutions are $(x + kb/g, y - ka/g)$, $g = \gcd(a, b)$.
 *  Unbounded side: pass $\pm 2 \cdot 10^{18}$.
 * Usage: ll x, y, n = diophBox(2, 3, 12, 0, 9, 0, 9, x, y);
 *  // n = 3: (0,4), (3,2), (6,0)
 * Time: O(\log \min(|a|, |b|))
 * Status: stress-tested against brute force
 */
#pragma once

#include "euclid.h"

typedef __int128 lll;
lll fdiv(lll a, lll b) { return a / b - (a % b && (a < 0) != (b < 0)); }
ll diophBox(ll a, ll b, ll c, ll x1, ll x2, ll y1, ll y2,
		ll& x, ll& y) {
	if (!a && !b) {
		if (c || x1 > x2 || y1 > y2) return 0;
		return x = x1, y = y1, (x2 - x1 + 1) * (y2 - y1 + 1);
	}
	ll u, v, g = euclid(a, b, u, v);
	if (c % g) return 0;
	lll X = (lll)u * (c / g), Y = (lll)v * (c / g),
		L = -4e36, R = 4e36;
	auto lim = [&](lll s, lll d, lll lo, lll hi) {
		if (d < 0) s = -s, d = -d, swap(lo, hi), lo = -lo, hi = -hi;
		if (!d) { if (s < lo || s > hi) L = 1, R = 0; return; }
		L = max(L, -fdiv(s - lo, d)), R = min(R, fdiv(hi - s, d));
	};
	lim(X, b / g, x1, x2), lim(Y, -a / g, y1, y2);
	if (L > R) return 0;
	lll k = b / g < 0 ? R : L;
	x = X + k * (b / g), y = Y - k * (a / g);
	return R - L + 1;
}
