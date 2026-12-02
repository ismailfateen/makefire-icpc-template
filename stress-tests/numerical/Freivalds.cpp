#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/numerical/Freivalds.h"
int main() {
	int fp = 0, tot = 0;
	rep(it,0,3000) {
		int n = (int)rnd(1, 8), m = (int)rnd(1, 8), k = (int)rnd(1, 8);
		ll p = it % 2 ? 1000000007 : (it % 4 == 0 ? 2999999929LL : 7);
		auto R = [&](int r, int c) { Mat M(r, vector<ll>(c)); for (auto& v : M) for (ll& x : v) x = rnd(0, p - 1); return M; };
		Mat A = R(n, m), B = R(m, k), C(n, vector<ll>(k));
		rep(i,0,n) rep(j,0,k) rep(l,0,m) C[i][j] = (C[i][j] + A[i][l] * B[l][j]) % p;
		assert(freivalds(A, B, C, p));
		Mat W = C;
		W[rnd(0, n - 1)][rnd(0, k - 1)] = (W[0][0] + rnd(1, p - 1)) % p;
		if (W != C) {
			tot++;
			if (freivalds(A, B, W, p, 20)) fp++;
			if (p > 100) assert(!freivalds(A, B, W, p));
		}
	}
	assert(fp == 0);
	int N = 1000;
	Mat A(N, vector<ll>(N, 3)), B = A, C(N, vector<ll>(N, 9 * N));
	auto t0 = clock();
	assert(freivalds(A, B, C, 1000000007));
	C[5][7]++;
	assert(!freivalds(A, B, C, 1000000007));
	cerr << "N=1000: " << double(clock() - t0) / CLOCKS_PER_SEC << "s, wrong tested " << tot << "\n";
	cout << "OK" << endl;
}
