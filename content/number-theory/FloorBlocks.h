/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: Splits $[1, n]$ into the $\le 2\sqrt{n}$ maximal blocks
 *  [l, r] on which $q = \lfloor n/i \rfloor$ is constant, in increasing
 *  order (q decreasing), calling f(l, r, q). ceilBlocks does the
 *  same for $q = \lceil n/i \rceil$, $i \in [1, n]$.
 *  $0 \le n \le 4 \cdot 10^{18}$ (n = 0: no calls). For
 *  $\lfloor n/i \rfloor, \lfloor m/i \rfloor$ together use r = min(n/(n/l), m/(m/l)) for $l \le \min(n, m)$.
 * Usage: ll s = 0; // sum of floor(n/i), i = 1..n
 *  floorBlocks(n, [\&](ll l, ll r, ll q) { s += (r-l+1) * q; });
 * Time: $O(\sqrt{n})$; $n = 10^{14}$: 0.1 s.
 * Status: blocks == brute for all n $\le$ 2000; endpoints/maximality
 *  for 3000 random n $\le$ 1e15 and n = 4e18; sum vs O(n) loop
 *  (n $\le$ 1e9) and hyperbola formula (n $\le$ 1e14)
 */
#pragma once

template<class F> void floorBlocks(ll n, F f) {
	for (ll l = 1, r; l <= n; l = r + 1)
		r = n / (n / l), f(l, r, n / l);
}
template<class F> void ceilBlocks(ll n, F f) {
	for (ll l = 1, r, q; l <= n; l = r + 1)
		q = (n + l - 1) / l, r = q > 1 ? (n - 1) / (q - 1) : n,
		f(l, r, q);
}
