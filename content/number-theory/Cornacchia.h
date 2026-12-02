/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Wikipedia (Cornacchia's algorithm)
 * Description: Given $d \ge 1$, $m \ge 2$, $\gcd(d, m) = 1$ and a root
 *  $0 \le r < m$ of $r^2 \equiv -d \pmod m$, finds the primitive solution
 *  ($x, y \ge 0$, $\gcd(x, y) = 1$) of $x^2 + d y^2 = m$ belonging to $r$
 *  ($x \equiv \pm r y$), or returns false. Every primitive solution belongs
 *  to some root, so for prime $m = p$ one call suffices, with
 *  r = sqrt(p - d \% p, p) from ModSqrt.h (no root: no solution).
 *  Non-primitive solutions: try $m / g^2$ for each $g^2 \mid m$.
 *  $x^2 + y^2 = p$ is solvable iff $p = 2$ or $p \equiv 1 \pmod 4$.
 * Usage: ll x, y; cornacchia(1, 13, 5, x, y); // 3^2 + 2^2 = 13
 * Time: O(\log m)
 * Status: stress-tested against brute force
 */
#pragma once

bool cornacchia(ll d, ll m, ll r, ll& x, ll& y) {
	ll a = m, b = min(r, m - r);
	while (b > m / max(b, 1LL)) a %= b, swap(a, b);
	ll t = m - b * b;
	if (t % d) return 0;
	t /= d, y = sqrtl(t);
	while (y * y > t) y--;
	while ((y + 1) * (y + 1) <= t) y++;
	return x = b, y * y == t;
}
