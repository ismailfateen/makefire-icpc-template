/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore (prefix function automaton)
 * Description: Automaton for matching s (lowercase): state k = length of the
 *  longest prefix of s that is a suffix of the text read so far, $0 \le k \le n$.
 *  a[k][c] = next state after reading char 'a'+c; a match ends whenever
 *  state n is entered. Typical use: DP over texts avoiding/containing s.
 * Usage: auto a = kmpAutomaton(s); int k = 0; for (char c : t) k = a[k][c-'a'];
 * Time: O(26n)
 * Status: stress-tested against brute force
 */
#pragma once

#include "KMP.h"

vector<array<int, 26>> kmpAutomaton(const string& s) {
	int n = sz(s); vi p = pi(s);
	vector<array<int, 26>> a(n + 1);
	rep(i,0,n+1) rep(c,0,26)
		a[i][c] = i < n && s[i] - 'a' == c ? i + 1
			: i ? a[p[i-1]][c] : 0;
	return a;
}
