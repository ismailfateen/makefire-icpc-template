/**
 * Author: Make Fire
 * Date: 2026-12-09
 * License: CC0
 * Source: folklore (AtCoder Library lazy\_segtree interface)
 * Description: Generic lazy segment tree: \textbf{edit only S, F and the five functions},
 *  the tree code never changes. 0-indexed, \textbf{half-open} $[a, b)$, $n \ge 1$.
 *  S = node value (monoid, op associative, e() its identity), F = lazy tag.
 *  mapping(f, s) applies tag f to a whole node with value s, comp(f, g) = tag meaning
 *  ``first g, then f'', id() = no-op tag. Needs mapping(f, op(x, y)) =
 *  op(mapping(f, x), mapping(f, y)); store the length in S if mapping needs it.
 *  upd(a, b, f) applies f to every element of $[a, b)$, query(a, b) = op over $[a, b)$
 *  (e() if empty). maxRight(a, g) = largest $r \in [a, n]$ with g(query(a, r)) true,
 *  for g monotone (true then false) with g(e()) true: ``first index where the prefix sum
 *  from a reaches k'', ``first element $\ge x$ after a''.
 *  Example below: range add, range sum + min. Range assign: F = \{bool has; ll v\}.
 *  Range affine: F = (mul, add), comp(f, g) = (f.m g.m, f.m g.a + f.a).
 *  Flip / reverse-style tags work the same way (store both answers in S).
 * Usage: vector<LSeg::S> v(n, {0, 0, 1}); LSeg st(v);
 *  st.upd(l, r, {5}); ll s = st.query(l, r).sum;
 *  int r = st.maxRight(l, [\&](LSeg::S s) { return s.sum < k; });
 * Time: O(\log N) per operation, O(N) build
 * Memory: 4N S's and 4N F's
 * Status: stress-tested vs naive array (2e4 runs, n=1..40, add+sum+min, and range
 *  affine mod p; maxRight vs linear scan incl. a = n, never/always true); n=q=5e5 in 0.57s
 */
#pragma once

struct LSeg {
	struct S { ll sum, mn; int len; };
	struct F { ll add; };
	static S op(S a, S b) { return {a.sum + b.sum, min(a.mn, b.mn), a.len + b.len}; }
	static S e() { return {0, LLONG_MAX, 0}; }
	static S mapping(F f, S s) { return {s.sum + f.add * s.len, s.len ? s.mn + f.add : s.mn, s.len}; }
	static F comp(F f, F g) { return {f.add + g.add}; }
	static F id() { return {0}; }

	int n; vector<S> t; vector<F> lz;
	LSeg(const vector<S>& v) : n(sz(v)), t(4 * n), lz(4 * n, id()) { build(v, 1, 0, n); }
	void build(const vector<S>& v, int x, int l, int r) {
		if (r - l == 1) { t[x] = v[l]; return; }
		int m = (l + r) / 2;
		build(v, 2 * x, l, m); build(v, 2 * x + 1, m, r); t[x] = op(t[2 * x], t[2 * x + 1]);
	}
	void app(int x, F f) { t[x] = mapping(f, t[x]); lz[x] = comp(f, lz[x]); }
	void push(int x) { app(2 * x, lz[x]); app(2 * x + 1, lz[x]); lz[x] = id(); }
	void upd(int a, int b, F f, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n;
		if (b <= l || r <= a) return;
		if (a <= l && r <= b) return app(x, f);
		push(x); int m = (l + r) / 2;
		upd(a, b, f, 2 * x, l, m); upd(a, b, f, 2 * x + 1, m, r);
		t[x] = op(t[2 * x], t[2 * x + 1]);
	}
	S query(int a, int b, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n;
		if (b <= l || r <= a) return e();
		if (a <= l && r <= b) return t[x];
		push(x); int m = (l + r) / 2;
		return op(query(a, b, 2 * x, l, m), query(a, b, 2 * x + 1, m, r));
	}
	template<class G> int maxRight(int a, G g) { S acc = e(); return walk(a, g, acc, 1, 0, n); }
	template<class G> int walk(int a, G& g, S& acc, int x, int l, int r) {
		if (r <= a) return n;
		if (a <= l) {
			S s = op(acc, t[x]);
			if (g(s)) { acc = s; return n; }
			if (r - l == 1) return l;
		}
		push(x); int m = (l + r) / 2, res = walk(a, g, acc, 2 * x, l, m);
		return res < n ? res : walk(a, g, acc, 2 * x + 1, m, r);
	}
};
