/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore, Hacker's Delight
 * Description: x \& -x: lowest set bit; x \& (x-1): clear it;
 *  x $|$ (x+1): set lowest 0 bit; \textasciitilde x \& (x+1): lowest 0 bit.
 *  Builtins (add ll for 64 bit: \_\_builtin\_popcountll etc.):
 *  popcount, ctz/clz (undefined for 0), parity, ffs (1-based, 0 if
 *  x = 0); \_\_lg(x) = $\lfloor \log_2 x \rfloor$ (x > 0, int or ll).
 *  nextComb(x): next larger number with the same popcount (Gosper),
 *  x > 0; k-subsets of n: x = (1LL<<k)-1 while x < 1LL<<n
 *  (0 < k <= n <= 62).
 *  subs(m, f): f(s) for all $s \subseteq m$ incl. 0 and m (decreasing);
 *  over all m < $2^n$ this is $3^n$ calls. sups(m, n, f): f(s) for
 *  all $m \subseteq s < 2^n$ (increasing). gray(i) and grayInv for
 *  $0 \le i < 2^{63}$; grayWalk(n, f): f(mask, b) for all $2^n$ masks,
 *  each obtained by toggling bit b of the previous (first f(0, -1)).
 *  toBase(x, b): digits of x in base b, least significant first,
 *  0 $\to$ empty; $b \ge 2$ needs $x \ge 0$; $b \le -2$ (e.g. negabinary)
 *  any x, digits in $[0, |b|)$. balTern(x): balanced ternary, digits
 *  in \{-1, 0, 1\}. fromBase(d, b) inverts both (balTern: b = 3).
 * Usage: for (ll x = 7; x < 1LL << 10; x = nextComb(x)) ...
 *  subs(m, [\&](int s) { ... });
 * Time: O(1) per step / digit
 * Status: vs brute force: Gosper all k-subsets n <= 16 and random
 *  62-bit; subs/sups all masks n <= 12 (3^n count); gray bijection,
 *  one-bit steps and inverse; toBase roundtrip for bases +-2..+-36,
 *  negabinary vs (x + M) ^ M, balanced ternary vs enumeration;
 *  3^16 submask steps + C(30,15) Gosper steps 0.54s
 */
#pragma once

ll nextComb(ll x) {
	ll c = x & -x, r = x + c;
	return (((r ^ x) >> 2) / c) | r;
}
template<class F> void subs(int m, F f) {
	for (int s = m;; s = (s - 1) & m) { f(s); if (!s) break; }
}
template<class F> void sups(int m, int n, F f) {
	for (int s = m; s < 1 << n; s = (s + 1) | m) f(s);
}
ll gray(ll i) { return i ^ i >> 1; }
ll grayInv(ll g) {
	for (int s = 1; s < 64; s *= 2) g ^= g >> s;
	return g;
}
template<class F> void grayWalk(int n, F f) {
	f(0, -1);
	for (int i = 1, m = 0; i < 1 << n; i++) {
		int b = __builtin_ctz(i);
		f(m ^= 1 << b, b);
	}
}
vi toBase(ll x, int b) {
	vi d;
	while (x) {
		ll r = x % b; x /= b;
		if (r < 0) r -= b, x++;
		d.push_back((int)r);
	}
	return d;
}
vi balTern(ll x) {
	vi d;
	while (x) {
		int r = int((x % 3 + 3) % 3);
		if (r == 2) r = -1;
		d.push_back(r), x = (x - r) / 3;
	}
	return d;
}
ll fromBase(const vi& d, int b) {
	ll x = 0;
	for (int i = sz(d); i--;) x = x * b + d[i];
	return x;
}
