#include "../utilities/template.h"

#include "../../content/number-theory/DivisorTransforms.h"

const ll MD = 998244353;
struct M { ll x; M(ll v = 0) : x((v % MD + MD) % MD) {}
	M operator+(M o) const { return M(x + o.x); }
	M operator-(M o) const { return M(x - o.x); }
	M operator*(M o) const { return M(x * o.x); }
	bool operator==(M o) const { return x == o.x; } };

mt19937_64 rng(12345);
ll rnd(ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); }

template<class T> void check(int n) {
	vector<T> a(n + 1), b(n + 1);
	rep(i,1,n + 1) a[i] = T(rnd(-1000, 1000)), b[i] = T(rnd(-1000, 1000));
	// zeta transforms vs brute
	vector<T> d = a, m = a, bd(n + 1), bm(n + 1);
	divSum(d); mulSum(m);
	rep(i,1,n + 1) rep(j,1,n + 1) if (j % i == 0) bd[j] = bd[j] + a[i], bm[i] = bm[i] + a[j];
	rep(i,1,n + 1) assert(d[i] == bd[i] && m[i] == bm[i]);
	divSum(d, 1); mulSum(m, 1);
	rep(i,1,n + 1) assert(d[i] == a[i] && m[i] == a[i]);
	// convolutions vs brute
	vector<T> g = gcdConv(a, b), l = lcmConv(a, b), bg(n + 1), bl(n + 1);
	assert(sz(g) == n + 1 && sz(l) == n + 1);
	rep(i,1,n + 1) rep(j,1,n + 1) {
		ll gg = __gcd(i, j), ll_ = (ll)i / gg * j;
		bg[gg] = bg[gg] + a[i] * b[j];
		if (ll_ <= n) bl[ll_] = bl[ll_] + a[i] * b[j];
	}
	rep(i,1,n + 1) assert(g[i] == bg[i] && l[i] == bl[i]);
}

int main() {
	rep(n,0,81) rep(it,0,30) check<ll>(n), check<M>(n);
	// independent: coprime ordered pairs in [1,n]^2 = 2*Phi(n) - 1
	{
		int n = 1000000;
		vector<ll> one(n + 1, 1); one[0] = 0;
		auto g = gcdConv(one, one);
		vector<int> phi(n + 1); iota(all(phi), 0);
		rep(p,2,n + 1) if (phi[p] == p) for (int j = p; j <= n; j += p) phi[j] -= phi[j] / p;
		ll S = 0;
		rep(i,1,n + 1) S += phi[i];
		assert(g[1] == 2 * S - 1);
		// gcd exactly k pairs = coprime pairs in [1, n/k]^2
		vector<ll> P(n + 1); rep(i,1,n + 1) P[i] = P[i - 1] + phi[i];
		rep(k,1,n + 1) assert(g[k] == 2 * P[n / k] - 1);
	}
	// timing at n = 1e7
	{
		int n = 10000000;
		vector<ll> f(n + 1); rep(i,1,n + 1) f[i] = i & 7;
		auto t0 = clock();
		divSum(f); divSum(f, 1); mulSum(f); mulSum(f, 1);
		double s = double(clock() - t0) / CLOCKS_PER_SEC;
		rep(i,1,n + 1) assert(f[i] == (i & 7));
		cerr << "4 transforms n=1e7: " << s << " s" << endl;
	}
	cout << "Tests passed!" << endl;
}
