/**
 * Author: Lukas Polacek
 * Date: 2009-10-26
 * License: CC0
 * Source: folklore
 * Description: Disjoint-set data structure on elements 0..n-1 (path
 *  compression + union by size). join(a, b) returns false if a, b were already
 *  in the same set. find(x) = representative, size(x) = size of x's set.
 *  \textbf{Use for} components under edge additions, Kruskal, deletions processed in
 *  reverse.
 * Usage: UF uf(n); uf.join(a, b); if (uf.sameSet(a, b)) cout << uf.size(a);
 * Time: $O(\alpha(N))$
 */
#pragma once

struct UF {
	vi e;
	UF(int n) : e(n, -1) {}
	bool sameSet(int a, int b) { return find(a) == find(b); }
	int size(int x) { return -e[find(x)]; }
	int find(int x) { return e[x] < 0 ? x : e[x] = find(e[x]); }
	bool join(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return false;
		if (e[a] > e[b]) swap(a, b);
		e[a] += e[b]; e[b] = a;
		return true;
	}
};
