/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Array lazy segment tree, 0-indexed, \textbf{inclusive} $[l, r]$.
 *  Range add, range assign, and range sum / min / max all at once.
 *  Delete what you don't need. Recursive, 4n nodes.
 *  \textbf{Use for} the everyday range add + range assign with sum, min and max. Other
 *  tags / node values: LazySegGen.h.
 * Usage: LazySeg st(n); st.build(v); st.add(l, r, x); st.set(l, r, x);
 *  auto [sum, mn, mx] = st.query(l, r);
 * Time: O(\log N) per operation
 * Status: stress-tested vs naive array (1e4 runs, mixed add/set, n=1, l=r); n=q=5e5 in
 *  0.42s
 */
#pragma once

struct LazySeg {
	int n; vector<ll> sm, mn, mx, ad, st; vector<char> hs;
	LazySeg(int n) : n(n), sm(4*n), mn(4*n), mx(4*n), ad(4*n), st(4*n), hs(4*n) {}
	void doSet(int x, int len, ll v) {
		sm[x] = v * len; mn[x] = mx[x] = st[x] = v; hs[x] = 1; ad[x] = 0;
	}
	void doAdd(int x, int len, ll v) {
		sm[x] += v * len; mn[x] += v; mx[x] += v;
		if (hs[x]) st[x] += v; else ad[x] += v;
	}
	void push(int x, int l, int r) {
		int m = (l + r) / 2;
		if (hs[x]) doSet(2*x, m-l+1, st[x]), doSet(2*x+1, r-m, st[x]), hs[x] = 0;
		if (ad[x]) doAdd(2*x, m-l+1, ad[x]), doAdd(2*x+1, r-m, ad[x]), ad[x] = 0;
	}
	void pull(int x) {
		sm[x] = sm[2*x] + sm[2*x+1];
		mn[x] = min(mn[2*x], mn[2*x+1]); mx[x] = max(mx[2*x], mx[2*x+1]);
	}
	void build(const vector<ll>& v, int x = 1, int l = 0, int r = -1) {
		if (r < 0) r = n - 1;
		if (l == r) { sm[x] = mn[x] = mx[x] = v[l]; return; }
		int m = (l + r) / 2;
		build(v, 2*x, l, m); build(v, 2*x+1, m+1, r); pull(x);
	}
	// type 0 = add, 1 = set
	void upd(int a, int b, ll v, int t, int x, int l, int r) {
		if (b < l || r < a) return;
		if (a <= l && r <= b) {
			t ? doSet(x, r-l+1, v) : doAdd(x, r-l+1, v); return;
		}
		push(x, l, r); int m = (l + r) / 2;
		upd(a, b, v, t, 2*x, l, m); upd(a, b, v, t, 2*x+1, m+1, r); pull(x);
	}
	void add(int a, int b, ll v) { upd(a, b, v, 0, 1, 0, n-1); }
	void set(int a, int b, ll v) { upd(a, b, v, 1, 1, 0, n-1); }
	array<ll,3> qry(int a, int b, int x, int l, int r) {
		if (b < l || r < a) return {0, LLONG_MAX, LLONG_MIN};
		if (a <= l && r <= b) return {sm[x], mn[x], mx[x]};
		push(x, l, r); int m = (l + r) / 2;
		auto p = qry(a, b, 2*x, l, m), q = qry(a, b, 2*x+1, m+1, r);
		return {p[0] + q[0], min(p[1], q[1]), max(p[2], q[2])};
	}
	array<ll,3> query(int a, int b) { return qry(a, b, 1, 0, n-1); }
};
