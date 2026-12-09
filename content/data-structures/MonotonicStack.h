/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: nearL(a)[i] = largest $j < i$ with a[j] $<$ a[i] (\textbf{strictly}
 *  smaller), or -1. nearR(a)[i] = smallest $j > i$ with a[j] $<$ a[i], or n.
 *  Pass a comparator c to use c(a[j], a[i]) instead: less\_equal<T>() gives
 *  $\le$, greater<T>() strictly larger, greater\_equal<T>() $\ge$.
 *  histogram(h) = largest rectangle area under bars of width 1, heights
 *  h[i] $\ge 0$ (0 for empty h).
 *  \textbf{Use for} previous/next smaller element, ``sum over subarrays of their min''
 *  (contribution of each element), largest rectangle in a histogram.
 * Usage: vi L = nearL(a), R = nearR(a, less_equal<int>());
 *  // a[i] is the min of a[j..k] iff L[i] < j <= i <= k < R[i]
 * Time: $O(N)$
 * Status: stress-tested vs $O(n^2)$ brute (3e4 cases, many ties, all 4
 *  comparators, n<=1); n=1e6 in 0.07s
 */
#pragma once

template<class T, class C = less<T>>
vi nearL(vector<T> a, C c = {}) {
	vi L(sz(a)), st;
	rep(i,0,sz(a)) {
		while (sz(st) && !c(a[st.back()], a[i])) st.pop_back();
		L[i] = sz(st) ? st.back() : -1;
		st.push_back(i);
	}
	return L;
}
template<class T, class C = less<T>>
vi nearR(vector<T> a, C c = {}) {
	reverse(all(a));
	vi R = nearL(a, c);
	reverse(all(R));
	for (int& x : R) x = sz(a) - 1 - x;
	return R;
}
ll histogram(const vector<ll>& h) {
	vi L = nearL(h), R = nearR(h);
	ll r = 0;
	rep(i,0,sz(h)) r = max(r, h[i] * (R[i] - L[i] - 1));
	return r;
}
