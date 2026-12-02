/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Counts $x \in [0, N]$ whose digits drive an automaton with states
 *  $0..S-1$ (start state 0) into a state x with ok(x). nxt(x, d, st) gives the state
 *  after appending digit d to state x (st = a nonzero digit was already placed,
 *  i.e. d is not the leading digit), or -1 to reject. Leading zeros are skipped
 *  (state stays 0), so the number 0 is counted iff ok(0). Memo is only used for
 *  non-tight, started states. In $[L, R]$: f(R) - f(L-1). For a modulus, reduce
 *  r in go. For N as a huge string, call the string overload; then
 *  f(L-1) = f(L) - [L ok]. Add more state (e.g. pair) by encoding it into one int.
 * Usage: // count x in [L, R] with digit sum divisible by k:
 *  auto f = [\&](ll N) { return digitDP(N, k, [\&](int x, int d, bool) {
 *  return (x + d) \% k; }, [](int x) { return x == 0; }); };
 *  ll ans = f(R) - f(L - 1);
 *  // no two adjacent equal digits (state = previous digit):
 *  digitDP(N, 10, [](int x, int d, bool st) { return st \&\& x == d ? -1 : d; }, [](int)
 *  { return 1; });
 * Time: O(\log_{10} N \cdot S \cdot 10)
 * Status: stress-tested against brute force
 */
#pragma once

template<class F, class G> ll digitDP(const string& s, int S, F nxt, G ok) {
	int n = sz(s);
	vector<vector<ll>> memo(n, vector<ll>(S, -1));
	auto go = [&](auto&& self, int i, int x, bool tight, bool st) -> ll {
		if (i == n) return ok(x);
		ll &m = memo[i][x];
		if (!tight && st && m >= 0) return m;
		ll r = 0; int lim = tight ? s[i] - '0' : 9;
		rep(d,0,lim+1) {
			bool t = tight && d == lim;
			if (!st && !d) r += self(self, i+1, x, t, 0);
			else if (int y = nxt(x, d, st); y >= 0) r += self(self, i+1, y, t, 1);
		}
		if (!tight && st) m = r;
		return r;
	};
	return go(go, 0, 0, 1, 0);
}
template<class F, class G> ll digitDP(ll N, int S, F nxt, G ok) {
	return N < 0 ? 0 : digitDP(to_string(N), S, nxt, ok);
}
