/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: cp-algorithms (Josephus problem)
 * Description: n people 0..n-1 in a circle; counting starts at 0
 *  and every k-th one is removed (first removed: (k-1) mod n).
 *  Returns the 0-indexed survivor, $n, k \ge 1$. josephus is
 *  O(n). josephusBig is for huge n, small k: $n \le 10^{18}$, uses
 *  $\approx k \ln(n/k) + k$ steps and that many ll of memory.
 *  josephus2(n) is k = 2: $2(n - 2^{\lfloor \log_2 n \rfloor})$.
 *  If counting starts at s, answer is (J + s) mod n.
 * Usage: josephus(7, 3) == 3; josephusBig(1e18, 1000);
 * Time: O(n) and $O(k \log n)$. n = 1e18: k = 1e5 takes 55 ms,
 *  24 MB; k = 1e6 takes 0.6 s, 270 MB. O(n), n = 1e8: 0.25 s.
 * Status: vs simulation (all n,k $\le$ 150; 3e4 random n $\le$ 500),
 *  Big vs O(n) for n $\le$ 1e7, k=2 formula vs Big up to 1e18
 */
#pragma once

ll josephus(ll n, ll k) {
	ll r = 0;
	for (ll i = 2; i <= n; i++) r = (r + k) % i;
	return r;
}
ll josephusBig(ll n, ll k) {
	if (k == 1) return n - 1;
	vector<ll> st;
	for (; n >= k; n -= n / k) st.push_back(n);
	ll r = josephus(n, k);
	for (; sz(st); st.pop_back()) {
		ll m = st.back();
		r -= m % k;
		r += r < 0 ? m : r / (k - 1);
	}
	return r;
}
ll josephus2(ll n) { return 2 * (n - (1LL << __lg(n))); }
