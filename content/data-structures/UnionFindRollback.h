/**
 * Author: Lukas Polacek, Simon Lindholm
 * Date: 2019-12-26
 * License: CC0
 * Source: folklore
 * Description: Disjoint-set data structure with undo, elements 0..n-1 (union
 *  by size, no path compression). join(a, b) returns false if already in the
 *  same set. rollback(t) undoes every join made after time() returned t
 *  (each successful join adds 2 to time()).
 *  If undo is not needed, skip st, time() and rollback().
 *  \textbf{Use for} ``rollback DSU'': undo joins in a DFS or divide and conquer
 *  (offline dynamic connectivity, D\&C over queries).
 * Usage: RollbackUF uf(n); int t = uf.time(); uf.join(a, b); uf.rollback(t);
 * Time: $O(\log(N))$
 * Status: tested as part of DirectedMST.h
 */
#pragma once

struct RollbackUF {
	vi e; vector<pii> st;
	RollbackUF(int n) : e(n, -1) {}
	int size(int x) { return -e[find(x)]; }
	int find(int x) { return e[x] < 0 ? x : find(e[x]); }
	int time() { return sz(st); }
	void rollback(int t) {
		for (int i = time(); i --> t;)
			e[st[i].first] = st[i].second;
		st.resize(t);
	}
	bool join(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return false;
		if (e[a] > e[b]) swap(a, b);
		st.push_back({a, e[a]});
		st.push_back({b, e[b]});
		e[a] += e[b]; e[b] = a;
		return true;
	}
};
