/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Trie of lowercase words (multiset). insert(s, d = 1) adds d copies
 *  of s. count(s) = copies of s, countPrefix(p) = number of inserted words (with
 *  multiplicity) having prefix p (countPrefix("") = total). erase(s) removes one
 *  copy and returns false if s is absent. find(s) = node reached by s, or -1.
 *  Nodes are never freed.
 * Usage: Trie t; t.insert("abc"); t.countPrefix("ab"); t.count("abc");
 *  t.erase("abc");
 * Time: O(|s|) per operation
 * Memory: O(26 \cdot \text{total length})
 * Status: stress-tested against brute force
 */
#pragma once

struct Trie {
	vector<array<int, 26>> nx; vi pre, cnt;
	Trie() : nx(1), pre(1), cnt(1) {}
	void insert(const string& s, int d = 1) {
		int u = 0; pre[0] += d;
		for (char ch : s) {
			int c = ch - 'a';
			if (!nx[u][c]) nx[u][c] = sz(nx), nx.push_back({}), pre.push_back(0), cnt.push_back(0);
			u = nx[u][c]; pre[u] += d;
		}
		cnt[u] += d;
	}
	int find(const string& s) { // node of s, or -1
		int u = 0;
		for (char ch : s) if (!(u = nx[u][ch - 'a'])) return -1;
		return u;
	}
	int count(const string& s) { int u = find(s); return u < 0 ? 0 : cnt[u]; }
	int countPrefix(const string& s) { int u = find(s); return u < 0 ? 0 : pre[u]; }
	bool erase(const string& s) {
		if (!count(s)) return false;
		insert(s, -1); return true;
	}
};
