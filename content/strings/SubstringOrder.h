/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: CSES Substring Order I/II, cp-algorithms
 * Description: k-th (1-indexed) lexicographically smallest nonempty
 *  substring of s. kth(k, 0): among distinct substrings (CSES 2108);
 *  kth(k, 1): among all $n(n+1)/2$ substrings counted with
 *  multiplicity (CSES 2109). Returns "" if k > total = D[m][0].
 *  byLen[L] = number of distinct substrings of length L (0 <= L <= n).
 *  Uses the map in SuffixAutomaton, so order is char order.
 * Usage: SubstringOrder so(s); string t = so.kth(k, 1);
 * Time: O(n \log \Sigma) build, O(|answer| \cdot \Sigma) per query
 * Status: stress-tested vs sorting all substrings (n <= 12,
 *  alphabets 1..3, all k), byLen vs set; n = 1e5 build+queries 0.05s
 */
#pragma once

#include "SuffixAutomaton.h"

struct SubstringOrder {
	SuffixAutomaton sa; vector<ll> D[2], byLen;
	SubstringOrder(const string& s) : sa(s), byLen(sz(s) + 2) {
		vi ord = sa.calcCnt();
		rep(m,0,2) D[m].assign(sz(sa.st), 0);
		for (int v : ord) {
			auto& x = sa.st[v];
			if (v) {
				D[0][v] = 1, D[1][v] = x.cnt;
				byLen[sa.st[x.link].len + 1]++, byLen[x.len + 1]--;
			}
			for (auto [c, u] : x.next) rep(m,0,2) D[m][v] += D[m][u];
		}
		rep(i,1,sz(byLen)) byLen[i] += byLen[i-1];
		byLen.pop_back();
	}
	string kth(ll k, bool m) {
		string r; int v = 0;
		if (k > D[m][0]) return r;
		while (k > 0) for (auto [c, u] : sa.st[v].next) {
			if (k > D[m][u]) { k -= D[m][u]; continue; }
			r += c, v = u, k -= m ? sa.st[u].cnt : 1;
			break;
		}
		return r;
	}
};
