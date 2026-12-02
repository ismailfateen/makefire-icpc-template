/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: SA-IS (Nong, Zhang, Chan 2009); Kasai for LCP
 * Description: Linear-time suffix array, drop-in replacement for SuffixArray.h
 *  with the same conventions: sa has size $n+1$ with sa[0] = n (empty suffix),
 *  lcp[i] = lcp(sa[i], sa[i-1]), lcp[0] = 0. Input must not contain nul chars.
 *  sais(v, K) is the raw routine: v[i] in [1, K) except v.back() = 0
 *  (a unique sentinel); returns the suffix array of v (sentinel first).
 *  Use it directly for integer alphabets (compress values first).
 * Usage: SuffixArrayLin S(s); S.sa[1] = start of smallest nonempty suffix
 * Time: O(n + K)
 * Status: stress-tested against brute force and SuffixArray.h
 */
#pragma once

vi sais(const vi& s, int K) {
	int n = sz(s);
	if (n == 1) return {0};
	vi sa(n), ls(n), bk(K + 1), lms, id(n, -1), b(K);
	ls[n-1] = 1;
	for (int i = n - 1; i--;)
		ls[i] = s[i] < s[i+1] || (s[i] == s[i+1] && ls[i+1]);
	for (int c : s) bk[c + 1]++;
	rep(i,0,K) bk[i+1] += bk[i];
	auto isL = [&](int i) { return i > 0 && ls[i] && !ls[i-1]; };
	auto induce = [&](const vi& v) {
		fill(all(sa), -1);
		rep(i,0,K) b[i] = bk[i+1];
		for (int j = sz(v); j--;) sa[--b[s[v[j]]]] = v[j];
		rep(i,0,K) b[i] = bk[i];
		rep(i,0,n) { int j = sa[i] - 1;
			if (j >= 0 && !ls[j]) sa[b[s[j]]++] = j; }
		rep(i,0,K) b[i] = bk[i+1];
		for (int i = n; i--;) { int j = sa[i] - 1;
			if (j >= 0 && ls[j]) sa[--b[s[j]]] = j; }
	};
	rep(i,1,n) if (isL(i)) lms.push_back(i);
	induce(lms);
	int c = 0, pr = -1;
	for (int x : sa) if (isL(x)) {
		bool d = pr < 0;
		for (int k = 0; !d; k++)
			if (s[x+k] != s[pr+k] || ls[x+k] != ls[pr+k]) d = 1;
			else if (k && isL(x+k)) break;
		id[x] = (c += d) - 1, pr = x;
	}
	vi r;
	for (int x : lms) r.push_back(id[x]);
	vi o = sais(r, c);
	for (int& x : o) x = lms[x];
	induce(o);
	return sa;
}

struct SuffixArrayLin {
	vi sa, lcp;
	SuffixArrayLin(const string& s) {
		int n = sz(s) + 1, k = 0;
		vi v(n), rk(n);
		rep(i,0,n-1) v[i] = (unsigned char)s[i];
		sa = sais(v, 256), lcp.assign(n, 0);
		rep(i,0,n) rk[sa[i]] = i;
		rep(i,0,n-1) {
			for (k && k--; v[i+k] == v[sa[rk[i]-1]+k]; k++);
			lcp[rk[i]] = k;
		}
	}
};
