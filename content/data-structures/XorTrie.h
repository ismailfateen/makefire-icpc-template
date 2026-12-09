/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Binary trie over B-bit numbers. Insert / erase (multiset),
 *  max and min of $x \oplus y$ over stored $y$. Trie must be non-empty for queries.
 *  Values in $[0, 2^B)$; ins(x, -1) erases one copy of a present x.
 *  Max xor subarray: insert prefix xors, query each prefix before inserting it.
 *  \textbf{Use for} max/min of x xor an element of a dynamic multiset, max xor pair,
 *  max xor subarray. Only elements of a[l..r]: PersistentTrie.h.
 * Usage: XorTrie t; t.ins(5); t.ins(5, -1); t.maxXor(x); t.minXor(x);
 * Time: O(B) per operation
 * Status: stress-tested vs multiset brute (5e3 runs, inserts/erases, dups, B=30
 *  values); 1e6 inserts + 2e6 queries in 0.9s
 */
#pragma once

struct XorTrie {
	static const int B = 30; // bits, use 60 and ll for 64-bit values
	vector<array<int,2>> nx{{0, 0}}; vi cnt{0};
	void ins(int x, int d = 1) {
		int u = 0; cnt[0] += d;
		for (int b = B - 1; b >= 0; b--) {
			int c = x >> b & 1;
			if (!nx[u][c]) nx[u][c] = sz(nx), nx.push_back({0, 0}), cnt.push_back(0);
			u = nx[u][c]; cnt[u] += d;
		}
	}
	int go(int x, bool mx) {
		int u = 0, r = 0;
		for (int b = B - 1; b >= 0; b--) {
			int c = (x >> b & 1) ^ mx, v = nx[u][c];
			if (v && cnt[v] > 0) u = v, r |= mx << b;
			else u = nx[u][c ^ 1], r |= !mx << b;
		}
		return r;
	}
	int maxXor(int x) { return go(x, 1); }
	int minXor(int x) { return go(x, 0); }
};
