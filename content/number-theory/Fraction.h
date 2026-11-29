/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Exact fraction $p/q$, always $q > 0$ and $\gcd(|p|, q) = 1$ (0 is 0/1).
 *  Intermediates are \_\_int128, so results are exact as long as the REDUCED
 *  result fits in ll. Comparisons are exact for any valid fractions. Division by 0 asserts.
 * Usage: Frac a(1, 3), b(-2, 4); Frac c = a + b * a / b - Frac(5);
 *  if (a < b) ...; cout << c << endl; // prints p/q
 * Time: O(\log) per operation
 * Status: stress-tested against brute force
 */
#pragma once

typedef __int128 lll;
lll gcd128(lll a, lll b) { return b ? gcd128(b, a % b) : a; }
struct Frac {
	ll p, q;
	Frac(lll a = 0, lll b = 1) {
		assert(b != 0);
		if (b < 0) a = -a, b = -b;
		lll g = gcd128(a < 0 ? -a : a, b);
		p = ll(a / g), q = ll(b / g);
	}
	Frac operator+(Frac o) const { return Frac((lll)p * o.q + (lll)o.p * q, (lll)q * o.q); }
	Frac operator-(Frac o) const { return Frac((lll)p * o.q - (lll)o.p * q, (lll)q * o.q); }
	Frac operator*(Frac o) const { return Frac((lll)p * o.p, (lll)q * o.q); }
	Frac operator/(Frac o) const { return Frac((lll)p * o.q, (lll)q * o.p); }
	bool operator<(Frac o) const { return (lll)p * o.q < (lll)o.p * q; }
	bool operator==(Frac o) const { return p == o.p && q == o.q; }
	friend ostream& operator<<(ostream& os, Frac f) { return os << f.p << '/' << f.q; }
};
