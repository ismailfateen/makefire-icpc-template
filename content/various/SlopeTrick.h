/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: slope trick (folklore, e.g. CF blog 47821)
 * Description: Maintains a convex piecewise linear f(x) with integer
 *  breakpoints, initially f = 0. addR(a) adds $\max(0, x-a)$,
 *  addL(a) adds $\max(0, a-x)$, addAbs(a) adds |x-a|.
 *  prefMin() sets $f(x) = \min_{y \le x} f(y)$, sufMin() uses $y \ge x$.
 *  shift(a, b) with $a \le b$ sets $f(x) = \min_{x-b \le y \le x-a} f(y)$
 *  (shift(a, a) is f(x-a)). mn = min of f, attained exactly on
 *  [lo(), hi()] ($\pm$IN if unbounded).
 * Usage: Slope s; for (ll x : a) s.prefMin(), s.addAbs(x);
 *  ll ans = s.mn; // min cost to make a nondecreasing
 * Time: $O(\log N)$ per operation
 * Status: stress-tested against brute force DP
 */
#pragma once

struct Slope {
	static constexpr ll IN = LLONG_MAX / 4;
	ll mn = 0, aL = 0, aR = 0;
	priority_queue<ll> L;
	priority_queue<ll, vector<ll>, greater<ll>> R;
	ll lo() { return sz(L) ? L.top() + aL : -IN; }
	ll hi() { return sz(R) ? R.top() + aR : IN; }
	void addR(ll a) {
		mn += max(0LL, lo() - a);
		L.push(a - aL), R.push(lo() - aR), L.pop();
	}
	void addL(ll a) {
		mn += max(0LL, a - hi());
		R.push(a - aR), L.push(hi() - aL), R.pop();
	}
	void addAbs(ll a) { addR(a), addL(a); }
	void prefMin() { R = {}; }
	void sufMin() { L = {}; }
	void shift(ll a, ll b) { aL += a, aR += b; }
};
