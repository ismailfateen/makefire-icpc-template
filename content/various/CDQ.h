/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: CDQ divide and conquer (folklore, Luogu P3810)
 * Description: Offline 3D dominance counting: for each i returns the
 *  number of $j \ne i$ with $a_j \le a_i$, $b_j \le b_i$, $c_j \le c_i$
 *  (all three non-strict; equal points count each other). Identical
 *  points are grouped first. Skeleton: sort by a, recurse on halves,
 *  then let the left half update the right half by a sweep on b with a
 *  BIT on c. The same skeleton handles an offline "time" dimension
 *  (a = time of update/query, left updates answer right queries).
 * Usage: vector<array<int,3>> p(n); vi cnt = dominance(p);
 * Time: $O(N \log^2 N)$
 * Status: stress-tested vs O(n$^2$) brute (3e4 cases, many
 *  duplicates/ties, n<=1, negatives); n=2e5 in 0.16s
 */
#pragma once

vi dominance(vector<array<int,3>> p) {
	int n = sz(p); vi id(n), res(n), g(n), cs, t(n + 1);
	iota(all(id), 0);
	sort(all(id), [&](int i, int j) { return p[i] < p[j]; });
	for (auto& x : p) cs.push_back(x[2]);
	sort(all(cs));
	vector<array<int,4>> v; // b, c, weight, answer
	rep(k,0,n) {
		int i = id[k];
		if (!k || p[i] != p[id[k-1]]) v.push_back({p[i][1],
			int(lower_bound(all(cs), p[i][2]) - cs.begin()), 0, 0});
		v.back()[2]++, g[i] = sz(v) - 1;
	}
	auto upd = [&](int i, int d) {
		for (i++; i <= n; i += i & -i) t[i] += d; };
	auto qry = [&](int i) { int s = 0;
		for (i++; i; i -= i & -i) s += t[i];
		return s; };
	vi o(sz(v)); iota(all(o), 0);
	auto cmp = [&](int x, int y) { return v[x][0] < v[y][0]; };
	function<void(int, int)> rec = [&](int l, int r) {
		if (r - l < 2) return;
		int m = (l + r) / 2, j = l;
		rec(l, m), rec(m, r);
		rep(k,m,r) {
			for (; j < m && !cmp(o[k], o[j]); j++)
				upd(v[o[j]][1], v[o[j]][2]);
			v[o[k]][3] += qry(v[o[k]][1]);
		}
		rep(k,l,j) upd(v[o[k]][1], -v[o[k]][2]);
		inplace_merge(o.begin() + l, o.begin() + m, o.begin() + r, cmp);
	};
	rec(0, sz(v));
	rep(i,0,n) res[i] = v[g[i]][3] + v[g[i]][2] - 1;
	return res;
}
