#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/AliensTrick.h"

typedef pair<ll, int> P;

// Problem 1: split a (nonneg) into exactly k segments, min sum of squares
ll segAliens(const vector<ll>& S, int k) {
	int n = sz(S) - 1; ll C = S[n] * S[n] + 1;
	return aliens(k, -C, C, [&](ll lam) {
		vector<P> d(n + 1, P(LLONG_MAX, 0));
		d[0] = P(0, 0);
		rep(i,1,n+1) rep(j,0,i) {
			ll s = S[i] - S[j];
			d[i] = min(d[i], P(d[j].first + s * s + lam, d[j].second + 1));
		}
		return d[n];
	});
}
ll segExact(const vector<ll>& S, int k) {
	int n = sz(S) - 1; const ll INF = LLONG_MAX / 4;
	vector<vector<ll>> d(k + 1, vector<ll>(n + 1, INF));
	d[0][0] = 0;
	rep(c,1,k+1) rep(i,1,n+1) rep(j,0,i) if (d[c-1][j] < INF) {
		ll s = S[i] - S[j];
		d[c][i] = min(d[c][i], d[c-1][j] + s * s);
	}
	return d[k][n];
}

// Problem 2: pick exactly k pairwise non-adjacent, max sum (via negation)
ll pickAliens(const vector<ll>& a, int k, ll C) {
	return -aliens(k, -C, C, [&](ll lam) {
		// best over prefix: maximize (val, -cnt)
		P no(0, 0), yes(LLONG_MIN / 4, 0); // as (val, -cnt)
		for (ll x : a) {
			P y(no.first + x - lam, no.second - 1);
			no = max(no, yes), yes = y;
		}
		P b = max(no, yes);
		return P(-b.first, -b.second);
	});
}
ll pickExact(const vector<ll>& a, int k) {
	const ll NEG = LLONG_MIN / 4; int n = sz(a);
	vector<array<ll, 2>> d(k + 1, {NEG, NEG}); // d[c][last taken]
	d[0][0] = 0;
	rep(i,0,n) {
		vector<array<ll, 2>> e(k + 1, {NEG, NEG});
		rep(c,0,k+1) {
			ll m = max(d[c][0], d[c][1]);
			e[c][0] = max(e[c][0], m);
			if (c < k && d[c][0] > NEG) e[c+1][1] = max(e[c+1][1], d[c][0] + a[i]);
		}
		d = e;
	}
	return max(d[k][0], d[k][1]);
}

int main() {
	rep(it,0,20000) {
		int n = (int)rnd(1, it < 100 ? 2 : 20);
		ll V = rnd(0, 3) ? rnd(0, 3) : rnd(0, 1000);
		bool eq = rnd(0, 5) == 0;
		vector<ll> a(n), S(n + 1);
		for (ll& x : a) x = eq ? V : rnd(0, V);
		rep(i,0,n) S[i+1] = S[i] + a[i];
		int k = (int)rnd(1, n);
		if (it % 3 == 0) k = n;
		if (it % 3 == 1) k = 1;
		assert(segAliens(S, k) == segExact(S, k));
	}
	rep(it,0,20000) {
		int n = (int)rnd(0, it < 100 ? 2 : 20);
		ll V = rnd(0, 3) ? rnd(0, 3) : rnd(0, 1000);
		bool eq = rnd(0, 5) == 0;
		vector<ll> a(n);
		for (ll& x : a) x = eq ? rnd(-V, V) : rnd(-V, V);
		if (eq) for (ll& x : a) x = a.empty() ? 0 : a[0];
		int mx = (n + 1) / 2, k = (int)rnd(0, mx);
		if (it % 3 == 0) k = mx;
		if (it % 3 == 1) k = min(1, mx);
		ll C = 2 * n * V + 1;
		assert(pickAliens(a, k, C) == pickExact(a, k));
	}
	int n = 100000; vector<ll> a(n);
	for (ll& x : a) x = rnd(-1e9, 1e9);
	auto t = clock();
	ll r = pickAliens(a, n / 3, 2LL * n * 1000000000 + 1);
	cerr << "n=1e5 pick: " << double(clock() - t) / CLOCKS_PER_SEC << "s" << endl;
	{ // independent check: regret greedy with linked list
		const ll NEG = -4e18 / 4; int m = n + 2;
		vector<ll> v(m, NEG); vi L(m), R(m);
		rep(i,0,n) v[i+1] = a[i];
		rep(i,0,m) L[i] = i - 1, R[i] = i + 1;
		set<pair<ll, int>> st;
		rep(i,1,n+1) st.insert({v[i], i});
		ll g = 0;
		rep(step,0,n/3) {
			auto [x, i] = *st.rbegin();
			g += x;
			int l = L[i], rr = R[i];
			st.erase({v[i], i}), st.erase({v[l], l}), st.erase({v[rr], rr});
			v[i] = (v[l] <= NEG || v[rr] <= NEG) ? NEG : v[l] + v[rr] - v[i];
			L[i] = l > 0 ? L[l] : 0, R[i] = rr < m - 1 ? R[rr] : m - 1;
			if (L[i] >= 0) R[L[i]] = i;
			if (R[i] < m) L[R[i]] = i;
			st.insert({v[i], i});
		}
		assert(g == r);
	}
	cout << r % 2 << " OK" << endl;
}
