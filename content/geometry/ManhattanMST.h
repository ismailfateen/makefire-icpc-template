/**
 * Author: chilli, Takanori MAEHARA
 * Date: 2019-11-02
 * License: CC0
 * Source: https://github.com/spaghetti-source/algorithm/blob/master/geometry/rectilinear_mst.cc
 * Description: Given N points (Point<int>), returns at most 4N edges
 *  \{w, i, j\} (i, j = 0-based indices into ps, $w = |x_i - x_j| + |y_i - y_j|$)
 *  that are guaranteed to contain a minimum spanning tree for Manhattan distance.
 *  Run Kruskal (sort + UnionFind) on the result to get the MST. w must fit in
 *  int ($|coords| \le 5 \cdot 10^8$).
 * Usage: auto e = manhattanMST(ps); sort(all(e)); UF uf(sz(ps)); ll tot = 0;
 *  for (auto [w, i, j] : e) if (uf.join(i, j)) tot += w;
 * Time: O(N \log N)
 * Status: Stress-tested
 */
#pragma once
#include "Point.h"

typedef Point<int> P;
vector<array<int, 3>> manhattanMST(vector<P> ps) {
	vi id(sz(ps));
	iota(all(id), 0);
	vector<array<int, 3>> edges;
	rep(k,0,4) {
		sort(all(id), [&](int i, int j) {
		     return (ps[i]-ps[j]).x < (ps[j]-ps[i]).y;});
		map<int, int> sweep;
		for (int i : id) {
			for (auto it = sweep.lower_bound(-ps[i].y);
				        it != sweep.end(); sweep.erase(it++)) {
				int j = it->second;
				P d = ps[i] - ps[j];
				if (d.y > d.x) break;
				edges.push_back({d.y + d.x, i, j});
			}
			sweep[-ps[i].y] = i;
		}
		for (P& p : ps) if (k & 1) p.x = -p.x; else swap(p.x, p.y);
	}
	return edges;
}
