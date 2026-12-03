/**
 * Author: Simon Lindholm
 * Date: 2016-12-09
 * License: CC0
 * Source: http://www.mimuw.edu.pl/~mucha/pub/mucha_sankowski_focs04.pdf
 * Description: Maximum matching in a general (non-bipartite) graph on N nodes
 *  (0-indexed); ed lists each undirected edge once as (a, b), $a \ne b$. Returns
 *  the matched pairs. Randomized (Tutte matrix modulo the prime mod of
 *  ModPow.h, uses rand()); fails with probability about $N / mod$.
 * Usage: vector<pii> m = generalMatching(n, ed); // sz(m) = matching size
 * Time: O(N^3), but the matrix grows to $2N - 2|\text{matching}|$, so
 *  up to 8x slower when the matching is small
 * Status: stress-tested vs bitmask DP (30k graphs n<=14, empty, $K_n$,
 *  multi-edges, both orientations; pairs checked valid); n=500 near-
 *  perfect 0.24s, n=500 matching 3 (stars) 1.6s
 */
#pragma once

#include "../numerical/MatrixInverse-mod.h"

vector<pii> generalMatching(int N, vector<pii>& ed) {
	vector<vector<ll>> mat(N, vector<ll>(N)), A;
	for (pii pa : ed) {
		int a = pa.first, b = pa.second, r = rand() % mod;
		mat[a][b] = r, mat[b][a] = (mod - r) % mod;
	}

	int r = matInv(A = mat), M = 2*N - r, fi, fj;
	assert(r % 2 == 0);

	if (M != N) do {
		mat.resize(M, vector<ll>(M));
		rep(i,0,N) {
			mat[i].resize(M);
			rep(j,N,M) {
				int r = rand() % mod;
				mat[i][j] = r, mat[j][i] = (mod - r) % mod;
			}
		}
	} while (matInv(A = mat) != M);

	vi has(M, 1); vector<pii> ret;
	rep(it,0,M/2) {
		rep(i,0,M) if (has[i])
			rep(j,i+1,M) if (A[i][j] && mat[i][j]) {
				fi = i; fj = j; goto done;
		} assert(0); done:
		if (fj < N) ret.emplace_back(fi, fj);
		has[fi] = has[fj] = 0;
		rep(sw,0,2) {
			ll a = modpow(A[fi][fj], mod-2);
			rep(i,0,M) if (has[i] && A[i][fj]) {
				ll b = A[i][fj] * a % mod;
				rep(j,0,M) A[i][j] = (A[i][j] - A[fi][j] * b) % mod;
			}
			swap(fi,fj);
		}
	}
	return ret;
}
