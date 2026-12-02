/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore (eertree)
 * Description: Palindromic tree of a lowercase string, built online with add(c).
 *  Node 0 = root of length -1, node 1 = empty string; nodes $\ge 2$ are exactly the
 *  distinct nonempty palindromes (so there are sz(len)-2 of them, at most n).
 *  Node v has length len[v], suffix link link[v] (longest proper palindromic
 *  suffix) and children nx[v][c] (0 = none). suf[i] = node of the longest
 *  palindromic suffix of s[0..i] (0-indexed). After calcCnt(), cnt[v] = number of
 *  occurrences of palindrome v in s.
 * Usage: Eertree t; for (char c : s) t.add(c); t.calcCnt();
 *  int distinct = sz(t.len) - 2, longestSufAt3 = t.len[t.suf[3]];
 * Time: O(n)
 * Status: stress-tested against brute force
 */
#pragma once

struct Eertree {
	vector<array<int, 26>> nx; vi len, link, cnt, suf; string s;
	int last = 1;
	Eertree() : nx(2), len{-1, 0}, link{0, 0}, cnt(2) {}
	void add(char ch) {
		int c = ch - 'a', i = sz(s); s += ch;
		auto get = [&](int v) {
			while (i - len[v] - 1 < 0 || s[i - len[v] - 1] != ch) v = link[v];
			return v;
		};
		int p = get(last);
		if (!nx[p][c]) {
			int l = p ? nx[get(link[p])][c] : 1;
			len.push_back(len[p] + 2); link.push_back(l);
			cnt.push_back(0); nx.push_back({});
			nx[p][c] = sz(len) - 1;
		}
		cnt[last = nx[p][c]]++; suf.push_back(last);
	}
	void calcCnt() { // call once, after all adds
		for (int v = sz(len) - 1; v > 1; v--) cnt[link[v]] += cnt[v];
	}
};
