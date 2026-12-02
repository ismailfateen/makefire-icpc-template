/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (parallel binary search)
 * Description: Offline binary search for q queries at once over T updates.
 *  reset() restores the initial state, apply(t) applies update t
 *  (0-indexed, called in order), check(i) says whether query i holds in the
 *  current state, and must be monotone in time. Returns, for each i, the
 *  least t in [0, T] such that check(i) is true after updates 0..t-1,
 *  or T+1 if it never is.
 * Usage: UF uf(n); vi when = parallelBS(q, sz(es), [\&]{ uf = UF(n); }, [\&](int t)
 *  { uf.join(es[t].first, es[t].second); }, [\&](int i)
 *  { return uf.sameSet(qs[i].first, qs[i].second); });
 * Time: O((T \cdot apply + Q \cdot check) \log T)
 * Status: stress-tested against brute force
 */
#pragma once

template<class R, class A, class C>
vi parallelBS(int q, int T, R reset, A apply, C check) {
	vi lo(q, 0), hi(q, T + 1);
	while (1) {
		vector<vi> b(T + 1); bool any = 0;
		rep(i,0,q) if (lo[i] < hi[i])
			b[(lo[i] + hi[i]) / 2].push_back(i), any = 1;
		if (!any) return lo;
		reset();
		rep(t,0,T+1) {
			for (int i : b[t]) check(i) ? hi[i] = t : lo[i] = t + 1;
			if (t < T) apply(t);
		}
	}
}
