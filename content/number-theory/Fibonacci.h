/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: fast doubling (folklore)
 * Description: fib(n, m) = \{F(n) mod m, F(n+1) mod m\}, F(0) = 0,
 *  F(1) = 1, for $0 \le n \le 2^{62}$, $1 \le m \le 10^{18}$ (uses
 *  \_\_int128). $F_{2k} = F_k(2F_{k+1} - F_k)$,
 *  $F_{2k+1} = F_k^2 + F_{k+1}^2$. Pisano period $\pi(m)$ (period of F
 *  mod m) is $\le 6m$: $\pi(2) = 3$, $\pi(5) = 20$, $\pi(p) \mid p - 1$ if
 *  $p \equiv \pm 1 \pmod 5$, $\pi(p) \mid 2(p+1)$ if $p \equiv \pm 2$,
 *  $\pi(p^k) \mid p^{k-1}\pi(p)$, $\pi(\mathrm{lcm}(a,b)) =
 *  \mathrm{lcm}(\pi(a), \pi(b))$; so F(F(n)) mod m = F(F(n) mod $\pi(m)$).
 *  Also $\gcd(F_a, F_b) = F_{\gcd(a,b)}$.
 * Usage: ll f = fib(n, mod).first;
 * Time: O(\log n)
 * Status: stress-tested vs iteration (n<=1e5, several m incl. 1) and
 *  Python big-int matrix power (n<=2^62, m=1e9+7, m~1e18);
 *  1e6 calls with m~1e18 in 0.65s
 */
#pragma once

pair<ll, ll> fib(ll n, ll m) {
	if (!n) return {0, 1 % m};
	auto [a, b] = fib(n / 2, m);
	ll c = (__int128)a * ((2 * b - a + m) % m) % m;
	ll d = ((__int128)a * a + (__int128)b * b) % m;
	if (n & 1) return {d, (c + d) % m};
	return {c, d};
}
