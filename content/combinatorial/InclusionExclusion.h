/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Inclusion-exclusion. inclExcl(k, f) = $\sum_{S \subseteq [k]} (-1)^{|S|} f(S)$,
 *  where $f(S)$ = number of objects having (at least) all bad properties in $S$;
 *  result = number of objects with no bad property. If $f$ only depends on $|S| = j$:
 *  $\sum_j (-1)^j \binom{k}{j} f(j)$, e.g. surjections $[n] \to [k]$: $f(j) = (k-j)^n$.
 *  notDiv(N, a) = number of $x \in [1, N]$ divisible by none of $a_i$ ($a_i \ge 1$, need not
 *  be coprime: uses lcm, branches with lcm $> N$ are pruned, so many $a_i$ are fine).
 *  Modulo M: let f return values mod M, then take (r mod M + M) mod M ($2^k M$ must fit).
 *  Coprime to $m$: a = distinct primes of $m$. For "at least one" use N - notDiv.
 * Usage: ll onto = inclExcl(k, [\&](int S) { return ipow(k - __builtin_popcount(S), n); });
 *  notDiv(100, {2, 3, 5}) == 26
 * Time: O(2^k) calls to f; notDiv $O(k \cdot \#\{\text{lcms} \le N\})$
 * Status: stress-tested against brute force
 */
#pragma once

template<class F> ll inclExcl(int k, F f) {
	ll r = 0;
	rep(S,0,1<<k) r += (__builtin_popcount(S) & 1 ? -1 : 1) * f(S);
	return r;
}

ll notDiv(ll N, const vector<ll>& a, int i = 0, ll d = 1) {
	if (i == sz(a)) return N / d;
	ll r = notDiv(N, a, i + 1, d), g = d / __gcd(d, a[i]);
	if (g <= N / a[i]) r -= notDiv(N, a, i + 1, g * a[i]);
	return r;
}
