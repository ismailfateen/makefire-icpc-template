/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: https://codeforces.com/blog/entry/83467 (Noam527)
 * Description: Turns a DS with LIFO undo into a queue: push(u) applies
 *  update u, pop() undoes the \textbf{oldest} update still applied.
 *  D needs add(U), int time(), rollback(t) (rollback(t) undoes all adds
 *  made after time() returned t), and the result of a set of updates
 *  must not depend on their order (e.g. DSU joins, insert in a set).
 *  Query d directly. pop() on an empty queue is not allowed.
 *  Each update is re-applied $O(\log Q)$ times amortized.
 *  \textbf{Use for} two pointers / sliding window over updates for a DS that can only
 *  undo its last update (e.g. DSU on a window of edges).
 * Usage: struct UF : RollbackUF { using RollbackUF::RollbackUF;
 *  void add(pii e) { join(e.first, e.second); } };
 *  QueueUndo<UF, pii> q(UF(n)); q.push({a, b}); q.pop(); q.d.find(a);
 * Time: $O(\log Q)$ amortized D.add/rollback per operation
 * Status: stress-tested with RollbackUF vs BFS after every op (4e3 runs,
 *  n=1..8, often empty, drained); n=2e5, 1e6 pushes, window 1e5 (pop
 *  when larger): 0.36s, 17 adds per push; window 1e3: 0.17s, 12
 */
#pragma once

template<class D, class U> struct QueueUndo {
	D d; vector<pair<U, int>> s; vi t; int na = 0; // 1 = A (front)
	QueueUndo(D d) : d(d) {}
	void push(U u, int a = 0) {
		t.push_back(d.time()), d.add(u), s.push_back({u, a}), na += a;
	}
	void undo(int i) { // undo s[i..]
		d.rollback(t[i]);
		rep(j,i,sz(s)) na -= s[j].second;
		s.resize(i), t.resize(i);
	}
	void pop() {
		if (!na) {
			auto v = s; undo(0);
			for (int i = sz(v); i--;) push(v[i].first, 1);
		} else if (!s.back().second) {
			vector<pair<U, int>> e[2];
			int i = sz(s);
			do --i, e[s[i].second].push_back(s[i]);
			while (sz(e[1]) < na && sz(e[1]) != sz(e[0]));
			undo(i);
			for (auto& v : e) for (int j = sz(v); j--;)
				push(v[j].first, v[j].second);
		}
		undo(sz(s) - 1);
	}
};
