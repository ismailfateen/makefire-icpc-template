/**
 * Author: Make Fire
 * Date: 2026-12-02
 * License: CC0
 * Source: Knuth, Dancing Links (Algorithm X)
 * Description: Exact cover. Columns 0..n-1; columns $\ge$ p are optional
 *  (covered at most once), the others exactly once (default p = n).
 *  addRow(id, cols) adds a row covering the given distinct columns.
 *  solve() returns true iff a cover exists; then ans holds the ids of the
 *  chosen rows (the structure is left modified). To count/enumerate all
 *  covers, record ans and return false instead of true when R[0] == 0.
 * Usage: DLX d(4); d.addRow(0, {0, 2}); d.addRow(1, {1, 3}); d.solve();
 * Time: Exponential; heuristic picks the column with fewest rows.
 * Status: stress-tested against brute force
 */
#pragma once

struct DLX {
	vi L, R, U, D, C, row, S, ans;
	int nw(int c, int r) {
		int x = sz(L);
		L.push_back(x), R.push_back(x), U.push_back(x);
		D.push_back(x), C.push_back(c), row.push_back(r);
		return x;
	}
	DLX(int n, int p = -1) : S(n + 1) {
		if (p < 0) p = n;
		rep(i,0,n + 1) nw(i, -1);
		rep(i,1,p + 1) L[i] = i - 1, R[i - 1] = i;
		L[0] = p, R[p] = 0;
	}
	void addRow(int id, vi cols) {
		int f = -1;
		for (int c : cols) {
			int x = nw(++c, id);
			U[x] = U[c], D[x] = c, D[U[c]] = x, U[c] = x, S[c]++;
			if (f < 0) f = x;
			else L[x] = L[f], R[x] = f, R[L[f]] = x, L[f] = x;
		}
	}
	void cover(int c) {
		L[R[c]] = L[c], R[L[c]] = R[c];
		for (int i = D[c]; i != c; i = D[i])
			for (int j = R[i]; j != i; j = R[j])
				U[D[j]] = U[j], D[U[j]] = D[j], S[C[j]]--;
	}
	void uncover(int c) {
		for (int i = U[c]; i != c; i = U[i])
			for (int j = L[i]; j != i; j = L[j])
				U[D[j]] = D[U[j]] = j, S[C[j]]++;
		L[R[c]] = R[L[c]] = c;
	}
	bool solve() {
		if (!R[0]) return 1;
		int c = R[0];
		for (int j = R[c]; j; j = R[j]) if (S[j] < S[c]) c = j;
		cover(c);
		for (int i = D[c]; i != c; i = D[i]) {
			ans.push_back(row[i]);
			for (int j = R[i]; j != i; j = R[j]) cover(C[j]);
			if (solve()) return 1;
			for (int j = L[i]; j != i; j = L[j]) uncover(C[j]);
			ans.pop_back();
		}
		uncover(c);
		return 0;
	}
};
