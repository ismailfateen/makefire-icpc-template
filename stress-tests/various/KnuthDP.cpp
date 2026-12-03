#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/KnuthDP.h"

int main() {
	rep(it,0,30000) {
		int n = (int)rnd(0, it < 100 ? 3 : 25), typ = (int)rnd(0, 2);
		ll V = rnd(0, 3) == 0 ? 0 : rnd(1, 10);
		bool eq = rnd(0, 4) == 0;
		vector<ll> w(n), S(n + 1);
		rep(i,0,n) w[i] = eq ? V : rnd(0, V), S[i+1] = S[i] + w[i];
		auto f = [&](int i, int j) {
			ll s = S[j] - S[i];
			return typ == 0 ? s : typ == 1 ? s * s : s * s * s + s;
		};
		auto a = knuth(n, f);
		// brute: closed-form dp[l][r] on elements, cost(l,r) = f(l, r+1)
		vector<vector<ll>> dp(n, vector<ll>(n, 0));
		for (int len = 2; len <= n; len++) rep(l,0,n-len+1) {
			int r = l + len - 1; ll b = LLONG_MAX;
			rep(k,l,r) b = min(b, dp[l][k] + dp[k+1][r]);
			dp[l][r] = b + f(l, r + 1);
		}
		rep(l,0,n) rep(r,l,n) assert(a[l][r+1] == dp[l][r]);
	}
	// known: piles 1..4 merged: optimal cost 19 for weights 1,2,3,4
	{
		vector<ll> S{0, 1, 3, 6, 10};
		auto a = knuth(4, [&](int i, int j) { return S[j] - S[i]; });
		assert(a[0][4] == 19);
	}
	int n = 3000; vector<ll> S(n + 1);
	rep(i,0,n) S[i+1] = S[i] + rnd(0, 1e9);
	auto t = clock();
	auto a = knuth(n, [&](int i, int j) { return S[j] - S[i]; });
	cerr << "n=3000: " << double(clock() - t) / CLOCKS_PER_SEC << "s" << endl;
	cout << a[0][n] % 2 << " OK" << endl;
}
