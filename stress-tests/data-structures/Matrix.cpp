#include "../utilities/template.h"
mt19937_64 rng(5);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/Matrix.h"

typedef vector<vector<unsigned long long>> VM;
VM mul(const VM& A, const VM& B, ll md) {
	int n = sz(A); VM C(n, vector<unsigned long long>(n));
	rep(i,0,n) rep(k,0,n) {
		unsigned __int128 s = 0;
		if (md) { rep(j,0,n) s += (unsigned __int128)A[i][j] * B[j][k]; s %= md; }
		else { unsigned long long t = 0; rep(j,0,n) t += A[i][j] * B[j][k]; s = t; }
		C[i][k] = (unsigned long long)s;
	}
	return C;
}

template<class T, int N, ll Md> void test(int iters) {
	rep(it,0,iters) {
		Matrix<T, N, Md> A;
		VM B(N, vector<unsigned long long>(N));
		ll hi = Md ? Md - 1 : (ll)4e18;
		int mode = (int)rnd(0, 3);
		rep(i,0,N) rep(j,0,N) {
			ll x = mode == 0 ? hi : mode == 1 ? rnd(0, min(hi, 2LL)) : rnd(0, hi);
			if (!Md && rnd(0, 1)) x = -x;
			A.d[i][j] = (T)x, B[i][j] = (unsigned long long)x;
		}
		VM P(N, vector<unsigned long long>(N));
		rep(i,0,N) P[i][i] = Md == 1 ? 0 : 1;
		array<T, N> v; vector<unsigned long long> w(N);
		rep(i,0,N) { ll x = Md ? rnd(0, Md - 1) : rnd(-100, 100); v[i] = (T)x; w[i] = x; }
		rep(p,0,201) {
			auto R = A ^ p;
			rep(i,0,N) rep(j,0,N) {
				assert((unsigned long long)R.d[i][j] == P[i][j]);
				if (Md) assert(R.d[i][j] >= 0 && R.d[i][j] < Md);
			}
			if (p % 37 == 0 || p < 3) {
				auto rv = R * v;
				rep(i,0,N) {
					unsigned __int128 s = 0; unsigned long long t = 0;
					rep(j,0,N) s += (unsigned __int128)P[i][j] * w[j], t += P[i][j] * w[j];
					unsigned long long e = Md ? (unsigned long long)(s % Md) : t;
					assert((unsigned long long)rv[i] == e);
				}
			}
			P = mul(P, B, Md);
		}
	}
}

int main() {
	test<ll, 1, 1000000007>(300); test<ll, 2, 1000000007>(300);
	test<ll, 3, 1000000007>(300); test<ll, 5, 2147483629>(100);
	test<ll, 3, 1>(100); test<ll, 3, 2>(300); test<ll, 4, 7>(300);
	test<ll, 1, 2>(100);
	test<unsigned long long, 3, 0>(300); test<unsigned long long, 1, 0>(100);
	// Fibonacci
	ll f[100]; f[0] = 0, f[1] = 1;
	rep(i,2,100) f[i] = (f[i-1] + f[i-2]) % 1000000007;
	Matrix<ll, 2, 1000000007> F; F.d = {{{{1, 1}}, {{1, 0}}}};
	rep(n,0,100) {
		assert((F^n).d[0][1] == f[n]);
		assert(((F^n) * array<ll, 2>{1, 0})[1] == f[n]);
	}
	assert((F^1000000000000000000LL).d[0][1] == 209783453); // F(1e18) mod 1e9+7
	Matrix<unsigned long long, 2> G; G.d = {{{{1, 1}}, {{1, 0}}}};
	assert((G^90).d[0][1] == 2880067194370816120ULL);
	// double
	Matrix<double, 2> D; D.d = {{{{0.5, 0.5}}, {{0.25, 0.75}}}};
	auto E = D ^ 60;
	assert(fabs(E.d[0][0] - 1.0 / 3) < 1e-9 && fabs(E.d[1][1] - 2.0 / 3) < 1e-9);
	auto dv = D * array<double, 2>{1, 1};
	assert(fabs(dv[0] - 1) < 1e-12);
	// timing
	{
		static Matrix<ll, 100, 1000000007> A;
		rep(i,0,100) rep(j,0,100) A.d[i][j] = rnd(0, 1000000006);
		auto t0 = clock();
		auto B = A ^ 1000000000000000000LL;
		ll h = 0; rep(i,0,100) h ^= B.d[i][i];
		fprintf(stderr, "N=100 p=1e18: %.2fs (%lld)\n", (double)(clock() - t0) / CLOCKS_PER_SEC, h);
	}
	cout << "Tests passed!" << endl;
}
