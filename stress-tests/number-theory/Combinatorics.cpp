#include "../utilities/template.h"

#include "../../content/number-theory/Combinatorics.h"

int main() {
	auto t0 = chrono::steady_clock::now();
	init();
	cout << "init N=" << N << ": " << chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count() << " ms" << endl;
	// arrays: fact[i] = i!, inv[i] * fact[i] == 1 for all i < N
	assert(fact[0] == 1 && inv[0] == 1);
	rep(i, 1, N) assert(fact[i] == fact[i - 1] * i % MOD);
	rep(i, 0, N) assert(fact[i] * inv[i] % MOD == 1);
	// independent: Wilson's theorem style check via pw, and known value 10! etc.
	assert(fact[10] == 3628800 && fact[20] == 146326063); // 20! mod 1e9+7
	// C, P vs Pascal / falling product for n < 2500
	const int K = 2500;
	vector<ll> row(1, 1);
	rep(n, 0, K) {
		rep(k, -3, n + 4) {
			ll e = 0 <= k && k <= n ? row[k] : 0;
			assert(C(n, k) == e);
			ll p = 0;
			if (0 <= k && k <= n) { p = 1; rep(j, 0, k) p = p * (n - j) % MOD; }
			if (k <= n) assert(P(n, k) == p);
		}
		vector<ll> nr(n + 2, 1);
		rep(k, 1, n + 1) nr[k] = (row[k - 1] + row[k]) % MOD;
		row = nr;
	}
	// negative and out-of-range arguments
	for (int n : {-5, -1}) for (int k : {-6, -5, -1, 0, 1, 3}) assert(C(n, k) == 0 && P(n, k) == 0);
	assert(C(5, 6) == 0 && P(5, 6) == 0 && C(0, 0) == 1 && P(0, 0) == 1 && P(7, 0) == 1);
	// large n near N-1 vs multiplicative formula with pw
	mt19937 rng(3);
	rep(it, 0, 20000) {
		int n = N - 1 - rng() % 1000, k = rng() % 60;
		if (rng() % 2) k = n - k;
		ll num = 1, den = 1;
		int kk = min(k, n - k);
		rep(j, 0, kk) num = num * (n - j) % MOD, den = den * (j + 1) % MOD;
		assert(C(n, k) == num * pw(den, MOD - 2) % MOD);
	}
	// Catalan check: C(2n,n)/(n+1)
	ll cat[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862};
	rep(n, 0, 10) assert(C(2 * n, n) * pw(n + 1, MOD - 2) % MOD == cat[n]);
	cout << "Tests passed!" << endl;
}
