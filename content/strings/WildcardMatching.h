/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Clifford, Clifford, Simple deterministic wildcard matching (2007)
 * Description: Returns all i such that pattern p matches t[i, i+|p|), where
 *  character w (in t and/or p) matches any single character. p nonempty.
 *  Computes $\sum_j P_j T_{i+j} (p_j - t_{i+j})^2$ with three FFTs
 *  (P, T = non-wildcard indicators); it is 0 exactly at matches.
 *  Chars are remapped to 1, 2, ... so precision is fine for $n \le 10^6$ (small alphabet).
 * Usage: vi pos = wildcardMatch("abcab", "?b"); // {0, 3}
 * Time: O((n+m) \log (n+m))
 * Status: stress-tested against brute force
 */
#pragma once

#include "../numerical/FastFourierTransform.h"

vi wildcardMatch(const string& t, const string& p,
		char w = '?') {
	int n = sz(t), m = sz(p); vi res;
	if (m > n) return res;
	int lo = 255;
	for (char c : t + p) if (c != w) lo = min(lo, (int)c);
	auto f = [&](const string& s, int e, bool r) {
		vd v(sz(s));
		rep(i,0,sz(s)) {
			char c = s[r ? sz(s) - 1 - i : i];
			if (c != w) v[i] = pow(c - lo + 1, e);
		}
		return v;
	};
	vd a = conv(f(p, 2, 1), f(t, 0, 0)), b = conv(f(p, 1, 1),
		f(t, 1, 0)), c = conv(f(p, 0, 1), f(t, 2, 0));
	rep(i,m-1,n) if (a[i] - 2 * b[i] + c[i] < 0.5)
		res.push_back(i - m + 1);
	return res;
}
