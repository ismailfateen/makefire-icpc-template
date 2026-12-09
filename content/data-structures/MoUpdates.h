/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (Mo's with updates, CF blog 72690)
 * Description: Mo's algorithm with point updates. You define add(i),
 *  del(i) (put/remove a[i] into/from the window) and calc(), reading
 *  the global array a. U[j] = \{p, v\}: the j-th update sets a[p] = v.
 *  Q[i] = \{l, r, t\}: 0-indexed \textbf{half-open} $[l, r)$ after the
 *  first t updates ($0 \le t \le$ sz(U)). An update is applied by
 *  swapping a[p] with the stored v, so applying it again undoes it.
 *  a and U are left in an arbitrary intermediate state.
 *  \textbf{Use for} Mo's algorithm when point updates are mixed in between the queries.
 * Usage: a = initial values; vi ans = moUpd(Q, U); // ans[i] for Q[i]
 * Time: $O(N^{5/3})$ for $N \approx Q \approx$ sz(U)
 * Status: stress-tested vs brute (distinct count, 2e4 cases, t=0/all,
 *  l==r, n=1); n=1e5, q=u=5e4 in 0.6s, q=u=1e5 in 1.2s
 */
#pragma once

vi a; // the array; add/del/calc read a[i]
void add(int i); // add a[i] to the window
void del(int i); // remove a[i]
int calc(); // answer for the current window

vi moUpd(vector<array<int, 3>> Q, vector<pii> U) {
	int L = 0, R = 0, T = 0, n = sz(a);
	int B = max(1, (int)cbrt(1.0 * n * n)); // tune
	vi s(sz(Q)), res = s;
	auto K = [&](int i) {
		int x = Q[i][0] / B, y = Q[i][1] / B, t = Q[i][2];
		return make_tuple(x, x & 1 ? -y : y, y & 1 ? -t : t);
	};
	iota(all(s), 0);
	sort(all(s), [&](int i, int j) { return K(i) < K(j); });
	auto app = [&](int j) {
		auto& [p, v] = U[j];
		bool in = L <= p && p < R;
		if (in) del(p);
		swap(a[p], v);
		if (in) add(p);
	};
	for (int qi : s) {
		auto [l, r, t] = Q[qi];
		while (L > l) add(--L);
		while (R < r) add(R++);
		while (L < l) del(L++);
		while (R > r) del(--R);
		while (T < t) app(T++);
		while (T > t) app(--T);
		res[qi] = calc();
	}
	return res;
}
