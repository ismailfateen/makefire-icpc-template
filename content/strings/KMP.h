/**
 * Author: Johan Sannemo
 * Date: 2016-12-15
 * License: CC0
 * Description: pi(s)[x] = length of the longest prefix of s that ends at x, other
 *  than s[0...x] itself, i.e. longest proper border of s[0..x]
 *  (abacaba $\to$ 0010123). match(s, pat) returns the 0-based start positions of
 *  all (possibly overlapping) occurrences of pat in s, in increasing order.
 *  pat must be nonempty and neither string may contain nul chars.
 * Usage: vi occ = match("aaaa", "aa"); // {0, 1, 2}
 * Time: O(n)
 * Status: Tested on kattis:stringmatching
 */
#pragma once

vi pi(const string& s) {
	vi p(sz(s));
	rep(i,1,sz(s)) {
		int g = p[i-1];
		while (g && s[i] != s[g]) g = p[g-1];
		p[i] = g + (s[i] == s[g]);
	}
	return p;
}

vi match(const string& s, const string& pat) {
	vi p = pi(pat + '\0' + s), res;
	rep(i,sz(p)-sz(s),sz(p))
		if (p[i] == sz(pat)) res.push_back(i - 2 * sz(pat));
	return res;
}
