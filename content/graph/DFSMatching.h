/**
 * Author: Lukas Polacek
 * Date: 2009-10-28
 * License: CC0
 * Source:
 * Description: Simple bipartite matching (Kuhn's algorithm). g[i] lists the
 *  right-side neighbours (0-indexed) of left vertex i, and btoa must be a vector
 *  of -1's whose size is the number of right vertices. Returns the size of the
 *  matching; btoa[j] = left vertex matched to right vertex j, or -1.
 *  Recursion depth up to the number of right vertices.
 * Time: O(VE)
 * Usage: vi btoa(m, -1); int k = dfsMatching(g, btoa);
 * Status: works
 */
#pragma once

bool find(int j, vector<vi>& g, vi& btoa, vi& vis) {
	if (btoa[j] == -1) return 1;
	vis[j] = 1; int di = btoa[j];
	for (int e : g[di])
		if (!vis[e] && find(e, g, btoa, vis)) {
			btoa[e] = di;
			return 1;
		}
	return 0;
}
int dfsMatching(vector<vi>& g, vi& btoa) {
	vi vis;
	rep(i,0,sz(g)) {
		vis.assign(sz(btoa), 0);
		for (int j : g[i])
			if (find(j, g, btoa, vis)) {
				btoa[j] = i;
				break;
			}
	}
	return sz(btoa) - (int)count(all(btoa), -1);
}
