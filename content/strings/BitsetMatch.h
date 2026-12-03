/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (shift-and), CF 914F
 * Description: Lowercase string s (0-indexed, |s| < BMN) with point
 *  updates set(i, c); count(l, r, t) = number of occurrences of t
 *  (nonempty) lying fully inside s[l..r] (inclusive).
 *  B[c] = bitset of positions of c; bit j of b = match starting at j.
 *  Large object: make it global or static.
 * Usage: static BitsetMatch bm(s);
 *  bm.set(3, 'x'); int c = bm.count(0, 9, "ab");
 * Time: O(1) set, O(BMN |t| / 64) count
 * Status: stress-tested vs naive (n <= 40, alphabets 1..3);
 *  n = 1e5, 1e5 ops with total |t| = 1e5: 0.5s
 */
#pragma once

const int BMN = 100001;
struct BitsetMatch {
	string s; array<bitset<BMN>, 26> B;
	BitsetMatch(const string& s) : s(s) {
		rep(i,0,sz(s)) B[s[i] - 'a'][i] = 1;
	}
	void set(int i, char c) {
		B[s[i] - 'a'][i] = 0, B[(s[i] = c) - 'a'][i] = 1;
	}
	int count(int l, int r, const string& t) {
		int m = sz(t);
		if (r - l + 1 < m) return 0;
		bitset<BMN> b; b.set();
		rep(i,0,m) b &= B[t[i] - 'a'] >> i;
		return int((b >> l).count() - (b >> (r - m + 2)).count());
	}
};
