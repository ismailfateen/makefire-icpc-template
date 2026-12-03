#include "../utilities/template.h"

#include "../../content/numerical/CharPoly.h"

mt19937_64 rng(11);
typedef vector<vector<ll>> Mat;

ll pw(ll b, ll e, ll md) {
	ll r = 1; b %= md;
	for (; e; e /= 2, b = b * b % md) if (e & 1) r = r * b % md;
	return r;
}
ll detMod(Mat a, ll md) {
	int n = sz(a); ll d = 1;
	rep(i,0,n) {
		int p = i;
		while (p < n && !a[p][i]) p++;
		if (p == n) return 0;
		if (p != i) swap(a[p], a[i]), d = (md - d) % md;
		d = d * a[i][i] % md;
		ll v = pw(a[i][i], md - 2, md);
		rep(r,i+1,n) {
			ll c = a[r][i] * v % md;
			rep(k,i,n) a[r][k] = ((a[r][k] - c * a[i][k]) % md + md) % md;
		}
	}
	return d;
}
// Leibniz expansion with polynomial entries (independent of Gauss)
vector<ll> leibniz(const Mat& a, ll md) {
	int n = sz(a);
	vector<ll> res(n + 1);
	vi p(n); iota(all(p), 0);
	do {
		int inv = 0;
		rep(i,0,n) rep(j,i+1,n) inv += p[i] > p[j];
		vector<ll> t{inv & 1 ? md - 1 : 1};
		rep(i,0,n) {
			// entry (xI - A)[i][p[i]]
			vector<ll> e{(md - a[i][p[i]]) % md};
			if (p[i] == i) e.push_back(1);
			vector<ll> u(sz(t) + sz(e) - 1);
			rep(x,0,sz(t)) rep(y,0,sz(e))
				u[x+y] = (u[x+y] + t[x] * e[y]) % md;
			t = u;
		}
		rep(i,0,sz(t)) res[i] = (res[i] + t[i]) % md;
	} while (next_permutation(all(p)));
	return res;
}
Mat randMat(int n, ll md, int type) {
	Mat a(n, vector<ll>(n));
	rep(i,0,n) rep(j,0,n) {
		ll v = (ll)(rng() % md);
		if (type == 1) v = 0; // zero
		if (type == 2 && rng() % 3) v = 0; // sparse
		if (type == 3 && j <= i) v = 0; // strictly upper (nilpotent)
		if (type == 4 && i != j) v = 0; // diagonal
		if (type == 5 && i > j + 1) v = 0; // already Hessenberg
		if (type == 6) v = (ll)(rng() % min(md, 2LL)); // 0/1
		a[i][j] = v;
	}
	if (type == 7 && n > 1) { // singular: row n-1 = row 0 + row 1
		rep(j,0,n) a[n-1][j] = (a[0][j] + (n > 2 ? a[1][j] : 0)) % md;
	}
	return a;
}
void checkCH(const Mat& a, const vector<ll>& p, ll md) {
	int n = sz(a);
	Mat r(n, vector<ll>(n)), pw(n, vector<ll>(n));
	rep(i,0,n) pw[i][i] = 1;
	rep(d,0,n+1) {
		rep(i,0,n) rep(j,0,n) r[i][j] = (r[i][j] + p[d] * pw[i][j]) % md;
		Mat q(n, vector<ll>(n));
		rep(i,0,n) rep(k,0,n) if (pw[i][k]) rep(j,0,n)
			q[i][j] = (q[i][j] + pw[i][k] * a[k][j]) % md;
		pw = q;
	}
	rep(i,0,n) rep(j,0,n) assert(r[i][j] == 0);
}

int main() {
	assert(charPoly({}, 7) == vector<ll>{1});
	ll mods[] = {2, 3, 5, 7, 998244353, 1000000007, 2147483647};
	int cnt = 0;
	for (ll md : mods) rep(it,0,1500) {
		int n = (int)(rng() % 7);
		Mat a = randMat(n, md, it % 8);
		auto p = charPoly(a, md);
		assert(sz(p) == n + 1 && p[n] == 1 % md);
		for (ll x : p) assert(0 <= x && x < md);
		if (md < 2000000000 && n <= 6) assert(p == leibniz(a, md)), cnt++;
		ll d = detMod(a, md);
		assert(d == (n & 1 ? (md - p[0]) % md : p[0]));
		ll tr = 0; rep(i,0,n) tr += a[i][i];
		if (n) assert(tr % md == (md - p[n-1]) % md);
		checkCH(a, p, md);
	}
	printf("leibniz checks: %d\n", cnt);
	// interpolation of det(cI - A) for larger n, big primes
	for (ll md : {998244353LL, 1000000007LL}) rep(it,0,60) {
		int n = (int)(rng() % 30) + 1;
		Mat a = randMat(n, md, it % 8);
		auto p = charPoly(a, md);
		rep(c,0,n+3) {
			ll x = (ll)(rng() % md);
			Mat b = a;
			rep(i,0,n) rep(j,0,n)
				b[i][j] = ((i == j ? x : 0) - a[i][j] + md) % md;
			ll v = 0;
			for (int i = n; i >= 0; i--) v = (v * x + p[i]) % md;
			assert(v == detMod(b, md));
		}
		if (n <= 15) checkCH(a, p, md);
	}
	puts("brute ok");
	// similarity invariance: charPoly(S A S^-1) == charPoly(A) via
	// elementary ops, n = 100
	{
		ll md = 998244353; int n = 100;
		Mat a = randMat(n, md, 0);
		auto p = charPoly(a, md);
		rep(it,0,200) {
			int i = (int)(rng() % n), j = (int)(rng() % n);
			if (i == j) continue;
			ll c = (ll)(rng() % md);
			rep(k,0,n) a[i][k] = (a[i][k] + c * a[j][k]) % md;
			rep(k,0,n) a[k][j] = (a[k][j] + (md - c) * a[k][i]) % md;
		}
		assert(charPoly(a, md) == p);
		ll d = detMod(a, md);
		assert(d == p[0]);
	}
	// timing n = 500
	ll md = 998244353; int n = 500;
	Mat a = randMat(n, md, 0);
	auto t0 = clock();
	auto p = charPoly(a, md);
	printf("n=500: %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	assert(detMod(a, md) == p[0]);
	ll x = 12345, v = 0;
	for (int i = n; i >= 0; i--) v = (v * x + p[i]) % md;
	rep(i,0,n) rep(j,0,n) a[i][j] = ((i == j ? x : 0) - a[i][j] + md) % md;
	assert(v == detMod(a, md));
	puts("Tests passed!");
}
