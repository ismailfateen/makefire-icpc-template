/**
 * Author: User adamant on CodeForces
 * Source: http://codeforces.com/blog/entry/12143
 * Description: For each position i in s (0-indexed), p[0][i] = k means the longest
 *  even palindrome centered between i-1 and i is s[i-k, i+k); p[1][i] = k means
 *  the longest odd palindrome centered at i is s[i-k, i+k] (length 2k+1).
 *  sz(p[0]) = n+1 (p[0][0] = p[0][n] = 0), sz(p[1]) = n.
 * Usage: array<vi, 2> p = manacher(s); int len = 2 * p[0][i]; // even, around i
 * Time: O(N)
 * Status: Stress-tested
 */
#pragma once

array<vi, 2> manacher(const string& s) {
	int n = sz(s);
	array<vi,2> p = {vi(n+1), vi(n)};
	rep(z,0,2) for (int i=0,l=0,r=0; i < n; i++) {
		int t = r-i+!z;
		if (i<r) p[z][i] = min(t, p[z][l+t]);
		int L = i-p[z][i], R = i+p[z][i]-!z;
		while (L>=1 && R+1<n && s[L-1] == s[R+1])
			p[z][i]++, L--, R++;
		if (R>r) l=L, r=R;
	}
	return p;
}
