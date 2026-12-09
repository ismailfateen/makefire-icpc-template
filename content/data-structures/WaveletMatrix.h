/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Claude, Navarro, Ordonez, The wavelet matrix (2012)
 * Description: Static array of ll (any values, compressed inside),
 *  0-indexed, ranges half-open [l, r). kth(l, r, k) is the k-th
 *  smallest of a[l..r) with k 0-indexed (needs k < r - l);
 *  less(l, r, x) counts i in [l, r) with a[i] < x.
 *  Uses about $n \log n$ bits (vs ints per level in WaveletTree.h).
 *  \textbf{Use for} ``wavelet'': k-th smallest, count of values $< x$ or in $[lo, hi]$
 *  in a static subarray; ll values, least memory.
 * Usage: WaveletMatrix w(a); ll med = w.kth(l, r, (r - l) / 2);
 *  int c = w.less(l, r, hi + 1) - w.less(l, r, lo); // in [lo,hi]
 * Time: $O(\log N)$ per query, $O(N \log N)$ build
 * Status: stress-tested against brute force
 */
#pragma once

struct WaveletMatrix {
	typedef unsigned long long U;
	struct BV {
		vector<U> w; vi c;
		BV(int n) : w(n / 64 + 1), c(sz(w) + 1) {}
		int rank(int i) { // number of ones in [0, i)
			U m = (1ULL << (i & 63)) - 1;
			return c[i >> 6] + __builtin_popcountll(w[i >> 6] & m);
		}
	};
	int h = 0; vector<ll> vs; vector<BV> lv; vi z;
	WaveletMatrix(const vector<ll>& a) : vs(a) {
		sort(all(vs)), vs.erase(unique(all(vs)), vs.end());
		int n = sz(a); vi v(n);
		rep(i,0,n)
			v[i] = int(lower_bound(all(vs), a[i]) - vs.begin());
		while ((1 << h) < sz(vs)) h++;
		for (int k = h; k--;) {
			BV b(n); vi l, r;
			rep(i,0,n) {
				if (v[i] >> k & 1) r.push_back(v[i]),
					b.w[i >> 6] |= 1ULL << (i & 63);
				else l.push_back(v[i]);
			}
			rep(i,0,sz(b.w))
				b.c[i + 1] = b.c[i] + __builtin_popcountll(b.w[i]);
			lv.push_back(b), z.push_back(sz(l));
			l.insert(l.end(), all(r)), v = l;
		}
	}
	ll kth(int l, int r, int k) {
		int res = 0;
		rep(j,0,h) {
			int a = lv[j].rank(l), b = lv[j].rank(r);
			int zs = (r - l) - (b - a);
			if (k < zs) l -= a, r -= b;
			else k -= zs, res |= 1 << (h - 1 - j),
				l = z[j] + a, r = z[j] + b;
		}
		return vs[res];
	}
	int less(int l, int r, ll x) {
		int y = int(lower_bound(all(vs), x) - vs.begin()), res = 0;
		if (y >> h) return r - l;
		rep(j,0,h) {
			int a = lv[j].rank(l), b = lv[j].rank(r);
			if (y >> (h-1-j) & 1)
				res += (r - l) - (b - a), l = z[j] + a, r = z[j] + b;
			else l -= a, r -= b;
		}
		return res;
	}
};
