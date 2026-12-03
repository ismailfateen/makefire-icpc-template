#include "../utilities/template.h"

#ifdef SMALL_S // test the memoized path heavily: copy of header with tiny S
#include SMALL_S
#else
#include "../../content/number-theory/DirichletSum.h"
#endif

typedef __int128 L;
string str(L x) { string s; bool neg = x < 0; if (neg) x = -x; do s += char('0' + x % 10), x /= 10; while (x); if (neg) s += '-'; reverse(all(s)); return s; }

// segmented brute: prefix sums of phi and mu up to n, checkpoints at multiples of step
void segBrute(ll n, ll step, vector<L>& ph, vector<ll>& mu) {
	ll R = sqrtl(n) + 2;
	vector<int> pr; vector<bool> c(R + 1);
	for (ll i = 2; i <= R; i++) if (!c[i]) { pr.push_back(i); for (ll j = i * i; j <= R; j += i) c[j] = 1; }
	const ll B = 1 << 20;
	vector<ll> rem(B), f(B); vector<int> m(B);
	L sp = 0; ll sm = 0;
	for (ll lo = 1; lo <= n; lo += B) {
		ll hi = min(n + 1, lo + B);
		rep(j, 0, hi - lo) rem[j] = f[j] = lo + j, m[j] = 1;
		for (ll p : pr) {
			if (p * p > hi) break;
			for (ll v = (lo + p - 1) / p * p; v < hi; v += p) {
				ll j = v - lo; int e = 0;
				while (rem[j] % p == 0) rem[j] /= p, e++;
				f[j] = f[j] / p * (p - 1);
				m[j] = e > 1 ? 0 : -m[j];
			}
		}
		rep(j, 0, hi - lo) {
			if (rem[j] > 1) f[j] = f[j] / rem[j] * (rem[j] - 1), m[j] = -m[j];
			sp += f[j], sm += m[j];
			if ((lo + j) % step == 0) ph.push_back(sp), mu.push_back(sm);
		}
	}
}

int main(int argc, char** argv) {
	init();
	// 1. linear-sieve-independent brute up to N (plain Eratosthenes style)
	const int N = 50000000;
	{
		vector<int> phi(N + 1); vector<signed char> mu(N + 1, 1); vector<bool> comp(N + 1);
		iota(all(phi), 0);
		for (int p = 2; p <= N; p++) if (!comp[p]) {
			for (ll j = p; j <= N; j += p) { if (j > p) comp[j] = 1; phi[j] -= phi[j] / p; mu[j] = -mu[j]; }
			for (ll j = (ll)p * p; j <= N; j += (ll)p * p) mu[j] = 0;
		}
		vector<ll> P(N + 1); vector<int> M(N + 1);
		rep(i, 1, N + 1) P[i] = P[i - 1] + phi[i], M[i] = M[i - 1] + mu[i];
		// all small n exhaustively, then sampled
		rep(n, 0, 200000) assert(mertens(n) == M[n] && phiSum(n) == P[n]);
		mt19937 rng(1);
		int cnt = 0;
		rep(it, 0, 3000) {
			int n = it < 100 ? N - it : it < 1000 ? S - 50 + it % 100 : rng() % (N + 1);
			assert(mertens(n) == M[n]);
			assert(phiSum(n) == P[n]);
			cnt++;
			if (it % 500 == 0) { mM.clear(); mP.clear(); } // fresh memo too
		}
		cout << "brute up to " << N << ": " << cnt << " samples ok" << endl;
	}
	// 2. second method: Phi(n) = (1 + sum_d mu(d) floor(n/d)^2) / 2
	auto viaMu = [](ll n) {
		L s = 0;
		for (ll l = 1, r; l <= n; l = r + 1) r = n / (n / l), s += (L)(mertens(r) - mertens(l - 1)) * (n / l) * (n / l);
		return (s + 1) / 2;
	};
	mt19937_64 rng(2);
	rep(it, 0, 30) {
		ll n = uniform_int_distribution<ll>(1, it < 20 ? (ll)1e9 : (ll)1e10)(rng);
		assert(phiSum(n) == viaMu(n));
	}
	// 3. known values (verified by segmented brute below with arg "big")
	assert(mertens(1000000000) == -222);
	assert(phiSum(1000000000) == (L)303963551173008414LL);
	vector<ll> Mk = {1, -1, 1, 2, -23, -48, 212, 1037, 1928, -222};
	ll p10 = 1;
	for (ll m : Mk) assert(mertens(p10) == m), p10 *= 10;
	if (argc > 1 && string(argv[1]) == "big") { // segmented brute to 1e9, checkpoints every 1e7
		vector<L> ph; vector<ll> mu;
		auto t0 = chrono::steady_clock::now();
		segBrute(1000000000, 10000000, ph, mu);
		cout << "segmented brute 1e9: " << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << " s" << endl;
		rep(i, 0, sz(ph)) assert(phiSum((i + 1) * 10000000LL) == ph[i] && mertens((i + 1) * 10000000LL) == mu[i]);
		cout << "M(1e9) = " << mu.back() << ", Phi(1e9) = " << str(ph.back()) << endl;
	}
	// 4. timing at 1e10 with fresh memo
	mM.clear(); mP.clear();
	auto t0 = chrono::steady_clock::now();
	ll m = mertens(10000000000LL);
	L p = phiSum(10000000000LL);
	double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
	cout << "n=1e10: " << s << " s, M = " << m << ", Phi = " << str(p) << endl;
	assert(p == viaMu(10000000000LL));
	mM.clear(); mP.clear();
	t0 = chrono::steady_clock::now();
	m = mertens(100000000000LL), p = phiSum(100000000000LL);
	s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
	cout << "n=1e11: " << s << " s, M = " << m << ", Phi = " << str(p) << endl;
	assert(p == viaMu(100000000000LL));
	cout << "Tests passed!" << endl;
}
