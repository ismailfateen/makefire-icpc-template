/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: Simulated annealing template, shown on TSP with 2-opt.
 *  Heuristic, no optimality guarantee. d = symmetric n x n cost
 *  matrix; returns the best tour found (permutation of 0..n-1) within
 *  TL seconds. Temperature goes geometrically from T0 to T1 by
 *  elapsed time; T0 ~ a typical bad delta, T1 ~ smallest relevant
 *  delta. Accept a move if delta <= 0 or with prob. exp(-delta/T).
 *  The move reverses p[i+1..j] (O(1) delta, O(n) apply). For another
 *  problem change the state, the move/delta and the apply.
 * Usage: vi tour = anneal(d, 1.9, 1e2, 1e-1);
 * Time: TL seconds
 * Status: vs brute force, n = 5..9, 600 instances (1/7 non-metric),
 *  TL = 0.03s: optimum hit 600/600. n = 1000 random points in a
 *  1e4 square, TL = 2s: 3\% shorter than nearest-neighbour + full
 *  2-opt, 1.07x the asymptotic estimate $0.7124\sqrt{nA}$
 */
#pragma once

vi anneal(vector<vector<double>>& d, double TL, double T0,
		double T1) {
	int n = sz(d); vi p(n); iota(all(p), 0);
	if (n < 4) return p;
	mt19937 rng(2);
	uniform_real_distribution<double> U(0, 1);
	auto st = chrono::steady_clock::now();
	double cur = 0, T = T0, best;
	rep(i,0,n) cur += d[p[i]][p[(i + 1) % n]];
	vi bp = p; best = cur;
	for (int it = 0;; it++) {
		if (!(it & 255)) {
			double t = chrono::duration<double>(
				chrono::steady_clock::now() - st).count() / TL;
			if (t >= 1) break;
			T = T0 * pow(T1 / T0, t);
		}
		int i = int(rng() % n), j = int(rng() % n);
		if (i > j) swap(i, j);
		if (i == j) continue;
		int a = p[i], b = p[i+1], c = p[j], e = p[(j + 1) % n];
		double dl = d[a][c] + d[b][e] - d[a][b] - d[c][e];
		if (dl <= 0 || U(rng) < exp(-dl / T)) {
			reverse(p.begin() + i + 1, p.begin() + j + 1), cur += dl;
			if (cur < best - 1e-9) best = cur, bp = p;
		}
	}
	return bp;
}
