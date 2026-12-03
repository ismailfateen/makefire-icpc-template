/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: generalized Euler theorem (folklore, e.g. CF 906D)
 * Description: tower(a, m) = $a_0^{a_1^{\cdots^{a_{k-1}}}} \bmod m$
 *  (right-assoc., $0^0 = 1$, empty tower = 1), $1 \le m \le 2^{31}$,
 *  $a_i \ge 0$. Generalized Euler, valid for any a (gcd(a, m) $\ne 1$ too):
 *  $a^e \equiv a^{(e \bmod \phi(m)) + \phi(m)} \pmod m$ if $e \ge \phi(m)$
 *  (needs e $\ge$ max prime exponent of m, and $\phi(m)$ is). Below
 *  $\phi(m)$ the exact e must be used: c[i] = min(true value of the
 *  tower from i, C) decides which case. Single power with huge e: same
 *  idea with (e mod phi, e $\ge$ phi) read from the input.
 * Usage: ll x = tower({2, 3, 4}, 1000); // 2^81 mod 1000
 * Time: $O(k + \sqrt m \log m)$
 * Status: stress-tested vs Python exact big ints (0s, 1s, m=1,
 *  a multiple of m, m<=1e9) and vs a period-detection brute on long
 *  towers; length 1e5, m~1e9 in 2ms
 */
#pragma once

ll phi(ll m) {
	ll r = m;
	for (ll p = 2; p * p <= m; p++) if (m % p == 0) {
		while (m % p == 0) m /= p;
		r -= r / p;
	}
	return m > 1 ? r - r / m : r;
}
ll mpow(ll b, ll e, ll m) {
	ll r = 1 % m;
	for (b %= m; e; e /= 2, b = b * b % m)
		if (e & 1) r = r * b % m;
	return r;
}
const ll C = 1LL << 31;
ll towerRec(vector<ll>& a, vector<ll>& c, int i, ll m) {
	if (i == sz(a) || m == 1) return 1 % m;
	ll ph = phi(m), e = c[i + 1];
	if (e >= ph) e = towerRec(a, c, i + 1, ph) + ph;
	return mpow(a[i], e, m);
}
ll tower(vector<ll> a, ll m) {
	int k = sz(a);
	vector<ll> c(k + 1, 1);
	for (int i = k; i--;) {
		if (a[i] == 1 || !c[i + 1]) continue;
		ll x = !!a[i], b = min(a[i], C);
		rep(j,0,c[i + 1]) if ((x = min(C, x * b)) >= C || !x) break;
		c[i] = x;
	}
	return towerRec(a, c, 0, m);
}
