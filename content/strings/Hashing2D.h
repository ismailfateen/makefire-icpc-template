/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: 2D polynomial hash of a char grid (mod $2^{64}-1$, H and C from
 *  Hashing.h, second base D for columns). Hash2D hg(g); hg.get(r1, c1, r2, c2)
 *  hashes the rectangle rows [r1, r2), cols [c1, c2) (0-indexed). find2D(g, p)
 *  returns all top-left corners (r, c) where pattern p occurs in grid g, in
 *  row-major order. Rows of a grid must have equal length.
 * Usage: Hash2D hg(g); H x = hg.get(0, 0, 2, 3);
 *  vector<pii> occ = find2D(g, p);
 * Time: O(nm) build, O(1) per query
 * Status: stress-tested against brute force
 */
#pragma once

#include "Hashing.h"

static const H D = (ll)1e9 + 21;
struct Hash2D {
	vector<vector<H>> h; vector<H> pr, pc;
	Hash2D(vector<string>& g) {
		int n = sz(g), m = n ? sz(g[0]) : 0;
		h.assign(n + 1, vector<H>(m + 1)); pr.assign(n + 1, 1); pc.assign(m + 1, 1);
		rep(i,0,n) pr[i+1] = pr[i] * C;
		rep(j,0,m) pc[j+1] = pc[j] * D;
		rep(i,0,n) rep(j,0,m)
			h[i+1][j+1] = h[i][j+1] * C + h[i+1][j] * D - h[i][j] * C * D + g[i][j];
	}
	H get(int r1, int c1, int r2, int c2) {
		return h[r2][c2] - h[r1][c2] * pr[r2-r1] - h[r2][c1] * pc[c2-c1]
			+ h[r1][c1] * pr[r2-r1] * pc[c2-c1];
	}
};
vector<pii> find2D(vector<string>& g, vector<string>& p) {
	vector<pii> res;
	int R = sz(p), Cc = R ? sz(p[0]) : 0;
	if (!R || sz(g) < R || sz(g[0]) < Cc) return res;
	Hash2D hg(g), hp(p); H x = hp.get(0, 0, R, Cc);
	rep(i,0,sz(g)-R+1) rep(j,0,sz(g[0])-Cc+1)
		if (hg.get(i, j, i + R, j + Cc) == x) res.push_back({i, j});
	return res;
}
