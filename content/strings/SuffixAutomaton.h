/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: cp-algorithms (suffix automaton)
 * Description: Suffix automaton of s: at most $\max(2n-1, n+1)$ states (state 0 =
 *  empty string, the root). Each state is a class of substrings with equal endpos
 *  set; len = longest one, link = suffix link, next = transitions.
 *  calcCnt() (call once; returns states in decreasing len order) fills
 *  cnt[v] = $|$endpos(v)$|$ = number of occurrences of every string in v.
 *  distinct() = number of distinct nonempty substrings; walk(t) = state of t or
 *  -1; occ(t) = occurrences of t (needs calcCnt, 0 if absent). Swap map for
 *  array<int,26> if speed matters (memory 2n*26 ints).
 * Usage: SuffixAutomaton sa(s); sa.calcCnt(); sa.distinct(); sa.occ("ab"); // 0 if absent
 * Time: O(n \log \Sigma) build
 * Memory: at most 2n states, 3n transitions
 * Status: stress-tested against brute force
 */
#pragma once

struct SuffixAutomaton {
	struct St { int len, link; ll cnt; map<char, int> next; };
	vector<St> st; int last = 0;
	SuffixAutomaton(const string& s) {
		st.reserve(2 * sz(s) + 1); st.push_back({0, -1, 0, {}});
		for (char c : s) extend(c);
	}
	void extend(char c) {
		int cur = sz(st), p = last;
		st.push_back({st[last].len + 1, 0, 1, {}});
		for (; p != -1 && !st[p].next.count(c); p = st[p].link) st[p].next[c] = cur;
		if (p != -1) {
			int q = st[p].next[c];
			if (st[p].len + 1 == st[q].len) st[cur].link = q;
			else {
				int cl = sz(st); st.push_back(st[q]);
				st[cl].len = st[p].len + 1; st[cl].cnt = 0;
				for (; p != -1 && st[p].next[c] == q; p = st[p].link) st[p].next[c] = cl;
				st[q].link = st[cur].link = cl;
			}
		}
		last = cur;
	}
	vi calcCnt() { // call once
		int n = sz(st); vi b(st[last].len + 2), ord(n);
		for (auto& x : st) b[x.len + 1]++;
		rep(i,1,sz(b)) b[i] += b[i-1];
		rep(v,0,n) ord[b[st[v].len]++] = v;
		reverse(all(ord));
		for (int v : ord) if (v) st[st[v].link].cnt += st[v].cnt;
		return ord;
	}
	ll distinct() { ll r = 0; rep(v,1,sz(st)) r += st[v].len - st[st[v].link].len; return r; }
	int walk(const string& t) { // state of t, or -1 if not a substring
		int v = 0;
		for (char c : t) { auto it = st[v].next.find(c); if (it == st[v].next.end()) return -1; v = it->second; }
		return v;
	}
	bool contains(const string& t) { return walk(t) >= 0; }
	ll occ(const string& t) { int v = walk(t); return v < 0 ? 0 : v ? st[v].cnt : st[last].len + 1; }
};
