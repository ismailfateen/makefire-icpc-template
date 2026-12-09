/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Block decomposition template, 0-indexed, \textbf{inclusive} $[l, r]$:
 *  range add, range sum. Each op = partial head + whole blocks + partial tail.
 *  sum[b] = true block sum (includes lz[b]); a[i] + lz[i / B] = true value.
 *  To adapt: keep per-block info (e.g. sorted copy for "count $\ge x$"), on
 *  partial updates rebuild the block, on whole blocks only touch the tag.
 *  Pick $B \approx \sqrt{N}$ (or balance the two costs).
 *  \textbf{Use for} when segment tree nodes can't be merged cheaply (e.g. count of
 *  elements $\ge x$ with range add: keep a sorted copy per block), or for odd per-block
 *  operations.
 * Usage: Sqrt s(v); s.add(l, r, x); ll t = s.query(l, r);
 * Time: $O(N / B + B)$ per operation
 * Status: stress-tested against brute force
 */
#pragma once

struct Sqrt {
	int n, B; vector<ll> a, sum, lz;
	Sqrt(const vector<ll>& v, int B = 320)
		: n(sz(v)), B(B), a(v), sum(n / B + 1), lz(n / B + 1) {
		rep(i,0,n) sum[i / B] += a[i];
	}
	void add(int l, int r, ll x) {
		for (; l <= r && l % B; l++) a[l] += x, sum[l / B] += x;
		for (; l + B - 1 <= r; l += B) lz[l / B] += x, sum[l / B] += x * B;
		for (; l <= r; l++) a[l] += x, sum[l / B] += x;
	}
	ll query(int l, int r) {
		ll res = 0;
		for (; l <= r && l % B; l++) res += a[l] + lz[l / B];
		for (; l + B - 1 <= r; l += B) res += sum[l / B];
		for (; l <= r; l++) res += a[l] + lz[l / B];
		return res;
	}
};
