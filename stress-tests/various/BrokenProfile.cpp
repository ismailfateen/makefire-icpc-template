#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/various/BrokenProfile.h"

int N, M; vector<string> G;
ll brute(int pos) { // first uncovered free cell must pair right or down
	while (pos < N * M && G[pos / M][pos % M] != '.') pos++;
	if (pos == N * M) return 1;
	int i = pos / M, j = pos % M; ll r = 0;
	G[i][j] = 'x';
	if (j + 1 < M && G[i][j+1] == '.')
		G[i][j+1] = 'x', r += brute(pos + 1), G[i][j+1] = '.';
	if (i + 1 < N && G[i+1][j] == '.')
		G[i+1][j] = 'x', r += brute(pos + 1), G[i+1][j] = '.';
	G[i][j] = '.';
	return r;
}

int main() {
	rep(it,0,20000) {
		N = (int)rnd(0, 6), M = N ? (int)rnd(1, 6) : 0;
		if (it % 10 == 0) N = 1;
		if (it % 10 == 0 && !M) M = (int)rnd(1, 6);
		int t = (int)rnd(0, 4);
		double p = t == 0 ? 0 : t == 1 ? 1 : rnd(0, 40) / 100.0;
		G.assign(N, string(M, '.'));
		rep(i,0,N) rep(j,0,M) if (rnd(0, 999) < p * 1000) G[i][j] = '#';
		vector<string> g = G;
		ll b = brute(0);
		assert(tilings(g) == b % 1000000007);
	}
	// known values
	auto full = [](int n, int m) { return vector<string>(n, string(m, '.')); };
	assert(tilings(full(8, 8)) == 12988816);
	assert(tilings(full(2, 10)) == 89);
	assert(tilings(full(3, 3)) == 0);
	assert(tilings(full(4, 4)) == 36);
	assert(tilings(full(3, 8)) == 153);
	assert(tilings({}) == 1);
	assert(tilings(full(1, 12)) == 1);
	// independent: n x 2 = Fibonacci mod p, n large
	{
		ll a = 1, b = 1; // F(0), F(1) tilings of 0x2, 1x2
		rep(i,1,1000) { ll c = (a + b) % 1000000007; a = b, b = c; }
		assert(tilings(full(1000, 2)) == b);
	}
	vector<string> g = full(1000, 12);
	rep(i,0,1000) rep(j,0,12) if (rnd(0, 99) == 0) g[i][j] = '#';
	auto t = clock();
	ll r = tilings(full(1000, 12));
	r += tilings(g);
	cerr << "2x n=1000 m=12: " << double(clock() - t) / CLOCKS_PER_SEC << "s" << endl;
	cout << r % 2 << " OK" << endl;
}
