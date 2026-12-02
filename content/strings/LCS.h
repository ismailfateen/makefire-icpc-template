/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Allison-Dix / Hyyro (bit-parallel LCS), Hirschberg (1975)
 * Description: Longest common subsequence. lcsLen(a, b) returns its length
 *  with a bit-parallel DP (fast: $|a|=|b|=10^5$ in $\approx$ 0.2s).
 *  lcsStr(a, b) returns one LCS string using Hirschberg's divide and conquer
 *  with linear memory (use when the $nm$ DP table does not fit).
 * Usage: int k = lcsLen(a, b); string w = lcsStr(a, b);
 * Time: lcsLen O(nm/64), lcsStr O(nm)
 * Status: stress-tested against brute force
 */
#pragma once

int lcsLen(const string& a, const string& b) {
	int W = sz(b) / 64 + 1, r = 0;
	vector<vector<uint64_t>> M(256, vector<uint64_t>(W));
	rep(i,0,sz(b)) M[(uint8_t)b[i]][i / 64] |= 1ULL << (i % 64);
	vector<uint64_t> S(W);
	for (char ch : a) {
		auto& X = M[(uint8_t)ch];
		uint64_t sh = 1, bo = 0;
		rep(k,0,W) {
			uint64_t x = S[k] | X[k], y = S[k] << 1 | sh;
			sh = S[k] >> 63;
			uint64_t d = x - y - bo;
			bo = x < y || (x == y && bo);
			S[k] = x & ~d;
		}
	}
	for (auto x : S) r += __builtin_popcountll(x);
	return r;
}

string lcsStr(const string& a, const string& b) {
	int n = sz(a), m = sz(b), h = n / 2, k = 0;
	if (!n || !m) return "";
	if (n == 1) return b.find(a[0]) == string::npos ? "" : a;
	auto row = [&](string x, string y) {
		vi d(sz(y) + 1);
		for (char c : x) for (int j = 0, p = 0; j < sz(y); j++) {
			int t = d[j+1];
			d[j+1] = c == y[j] ? p + 1 : max(t, d[j]);
			p = t;
		}
		return d;
	};
	vi L = row(a.substr(0, h), b),
		R = row(string(a.rbegin(), a.rend() - h),
			string(b.rbegin(), b.rend()));
	rep(j,0,m+1) if (L[j] + R[m-j] > L[k] + R[m-k]) k = j;
	return lcsStr(a.substr(0, h), b.substr(0, k))
		+ lcsStr(a.substr(h), b.substr(k));
}
