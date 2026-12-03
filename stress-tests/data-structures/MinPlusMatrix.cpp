#include "../utilities/template.h"
mt19937_64 rng(11);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/MinPlusMatrix.h"

// dp over exactly k edges, using __int128 so nothing overflows
typedef __int128 L;
const L BIG = (L)1 << 120;
vector<vector<L>> brute(const MPM& A, int k) {
	int n = sz(A);
	vector<vector<L>> d(n, vector<L>(n, BIG));
	rep(i,0,n) d[i][i] = 0;
	rep(s,0,k) {
		vector<vector<L>> e(n, vector<L>(n, BIG));
		rep(i,0,n) rep(m,0,n) if (d[i][m] < BIG) rep(j,0,n)
			if (A[m][j] < MPINF) e[i][j] = min(e[i][j], d[i][m] + A[m][j]);
		d = e;
	}
	return d;
}

int main(int argc, char** argv) {
	bool quick = argc > 1;
	rep(it,0,20000) {
		int n = (int)rnd(1, 6), k = (int)rnd(0, 40);
		int dens = (int)rnd(0, 10);
		bool neg = it % 3 == 0, big = it % 7 == 0;
		MPM A(n, vector<ll>(n, MPINF));
		rep(i,0,n) rep(j,0,n) if (rnd(0, 9) < dens)
			A[i][j] = big ? rnd(1e15, 1e17) : neg ? rnd(-50, 50) : rnd(0, 100);
		auto R = mpPow(A, k);
		auto E = brute(A, k);
		rep(i,0,n) rep(j,0,n) {
			ll exp = E[i][j] >= MPINF ? MPINF : (ll)E[i][j];
			assert(R[i][j] == exp);
		}
		if (!big) { // max-plus via negation
			MPM B = A;
			for (auto& r : B) for (ll& x : r) if (x < MPINF) x = -x;
			auto RB = mpPow(B, k);
			// brute max-plus
			int m = n;
			vector<vector<ll>> d(m, vector<ll>(m, LLONG_MIN));
			rep(i,0,m) d[i][i] = 0;
			rep(s,0,k) {
				vector<vector<ll>> e(m, vector<ll>(m, LLONG_MIN));
				rep(i,0,m) rep(x,0,m) if (d[i][x] > LLONG_MIN) rep(j,0,m)
					if (A[x][j] < MPINF) e[i][j] = max(e[i][j], d[i][x] + A[x][j]);
				d = e;
			}
			rep(i,0,m) rep(j,0,m) assert(RB[i][j] == MPINF ?
				d[i][j] == LLONG_MIN : -RB[i][j] == d[i][j]);
		}
	}
	{ // saturation: nonneg weights, k = 1e18, weights up to 1e17
		int n = 4; MPM A(n, vector<ll>(n, MPINF));
		A[0][1] = 1e17, A[1][0] = 0, A[2][2] = 1, A[3][3] = 0;
		auto R = mpPow(A, (ll)1e18);
		// 0->0 in 1e18 edges: 5e17 cycles of cost 1e17 -> saturates
		assert(R[0][0] == MPINF && R[0][1] == MPINF);
		assert(R[2][2] == (ll)1e18 && R[3][3] == 0 && R[0][2] == MPINF);
		auto R2 = mpPow(A, (ll)1e18 + 1);
		assert(R2[1][0] == MPINF && R2[2][2] == (ll)1e18 + 1);
		A[1][0] = MPINF - 1, A[0][1] = MPINF - 1; // near-INF entries
		auto R3 = mpPow(A, 3);
		assert(R3[0][1] == MPINF);
	}
	{ // independent: cycle of length 5, weight 1 each: exactly k edges
		int n = 5; MPM A(n, vector<ll>(n, MPINF));
		rep(i,0,n) A[i][(i + 1) % n] = 1;
		ll k = (ll)1e18 + 3;
		auto R = mpPow(A, k);
		rep(i,0,n) rep(j,0,n) assert(R[i][j] ==
			(((j - i) % 5 + 5) % 5 == k % 5 ? k : MPINF));
		// at most k edges via 0 self-loops
		rep(i,0,n) A[i][i] = 0;
		auto R2 = mpPow(A, 3);
		rep(j,0,n) assert(R2[0][j] == (j <= 3 ? j : MPINF));
	}
	if (!quick) {
		int n = 100; MPM A(n, vector<ll>(n));
		for (auto& r : A) for (ll& x : r) x = rnd(1, 2); // finite
		auto t0 = chrono::steady_clock::now();
		auto R = mpPow(A, (ll)1e18);
		double t = chrono::duration<double>(
			chrono::steady_clock::now() - t0).count();
		printf("n=100 k=1e18: %.3fs (R00 %lld)\n", t, R[0][0]);
		// weight-1 edges form a dense random digraph: all = k
		rep(i,0,n) rep(j,0,n) assert(R[i][j] == (ll)1e18);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
