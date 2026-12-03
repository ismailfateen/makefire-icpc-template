#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }

const ll INF = 1e18;
vector<ll> prv, cur;
function<ll(int, int)> cost;
#include "../../content/various/DivideAndConquerDP.h"

ll solveDC(int n, int K) {
	prv.assign(n + 1, INF), cur.assign(n + 1, INF);
	prv[0] = 0;
	rep(j,0,K) DP().solve(0, n+1), swap(prv, cur);
	return prv[n];
}
ll brute(int n, int K) {
	vector<ll> p(n + 1, INF), c(n + 1);
	p[0] = 0;
	rep(j,0,K) {
		rep(i,0,n+1) {
			c[i] = INF;
			rep(k,0,i) if (p[k] < INF) c[i] = min(c[i], p[k] + cost(k, i));
		}
		swap(p, c);
	}
	return p[n];
}

int main() {
	rep(it,0,30000) {
		int n = (int)rnd(0, it < 200 ? 2 : 30);
		int K = (int)rnd(1, max(n, 1) + 1); // K > n: infeasible -> INF
		int V = (int)rnd(0, 4) ? (int)rnd(1, 4) : 0;
		vector<ll> a(n), S(n + 1);
		for (ll& x : a) x = rnd(0, V);
		rep(i,0,n) S[i+1] = S[i] + a[i];
		vector<vector<ll>> pairs(n + 1, vector<ll>(n + 1, 0));
		rep(k,0,n) {
			map<ll, int> cnt; ll s = 0;
			rep(i,k,n) s += cnt[a[i]]++, pairs[k][i+1] = s;
		}
		if (it % 2) cost = [&](int k, int i) { return (S[i] - S[k]) * (S[i] - S[k]); };
		else cost = [&](int k, int i) { return pairs[k][i]; };
		ll r1 = solveDC(n, K), r2 = brute(n, K);
		assert(r1 == r2);
		if (K <= n) assert(r1 < INF);
	}
	int n = 100000, K = 20;
	vector<ll> S(n + 1);
	rep(i,0,n) S[i+1] = S[i] + rnd(0, 1e4);
	cost = [&](int k, int i) { return (S[i] - S[k]) * (S[i] - S[k]); };
	auto t = clock();
	ll r = solveDC(n, K);
	cerr << "n=1e5 K=20: " << double(clock() - t) / CLOCKS_PER_SEC << "s" << endl;
	cout << r % 2 << " OK" << endl;
}
