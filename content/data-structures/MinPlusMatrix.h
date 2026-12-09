/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (tropical semiring)
 * Description: (min, +) matrix product and power, n x n, 0-indexed,
 *  MPINF = no edge / no walk. A[u][v] = weight of edge u $\to$ v
 *  (min over parallel edges). mpPow(A, k)[u][v] = min weight of a
 *  walk u $\to$ v with \textbf{exactly} k edges ($k \ge 0$; k = 0
 *  gives 0 on the diagonal). At most k edges: set A[v][v] = min(.,0).
 *  Never adds MPINF; sums are capped at MPINF, so with all weights
 *  $\ge 0$ any k works (answers $\ge$ MPINF read as MPINF). With
 *  negative weights need $\max |w| \cdot k <$ MPINF (only walks of
 *  $\le k$ edges are ever formed). (max, +): negate A, run, negate
 *  the result (MPINF becomes "no walk").
 *  \textbf{Use for} shortest walk with exactly (or at most) k edges for huge k, DP
 *  transitions of the form min(dp + cost).
 * Usage: auto R = mpPow(A, k); ll d = R[s][t]; // d == MPINF: none
 * Time: $O(n^3 \log k)$
 * Status: stress-tested vs O($n^2 k$) DP (2e4 random graphs, n $\le$ 6,
 *  k $\le$ 40, missing edges, negative weights, k = 0, weights near
 *  1e17 with k = 1e18 saturating, max-plus via negation);
 *  n = 100, k = 1e18 dense in 0.08s
 */
#pragma once

typedef vector<vector<ll>> MPM;
const ll MPINF = LLONG_MAX / 2;
MPM mpMul(const MPM& A, const MPM& B) {
	int n = sz(A); MPM C(n, vector<ll>(n, MPINF));
	rep(i,0,n) rep(k,0,n) if (A[i][k] < MPINF) rep(j,0,n)
		if (B[k][j] < MPINF)
			C[i][j] = min({C[i][j], A[i][k] + B[k][j], MPINF});
	return C;
}
MPM mpPow(MPM b, ll k) {
	int n = sz(b); MPM r(n, vector<ll>(n, MPINF));
	rep(i,0,n) r[i][i] = 0;
	for (; k; b = mpMul(b, b)) {
		if (k & 1) r = mpMul(r, b);
		if (!(k >>= 1)) break;
	}
	return r;
}
