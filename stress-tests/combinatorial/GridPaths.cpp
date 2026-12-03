#include "../utilities/template.h"
mt19937_64 rng(10);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/combinatorial/GridPaths.h"

ll brute(int H, int W, const vector<pii>& b) {
	vector<vector<ll>> dp(H + 1, vector<ll>(W + 1));
	set<pii> bl(all(b));
	rep(i,0,H+1) rep(j,0,W+1) {
		if (bl.count({i, j})) continue;
		if (!i && !j) dp[i][j] = 1;
		if (i) dp[i][j] += dp[i-1][j];
		if (j) dp[i][j] += dp[i][j-1];
		dp[i][j] %= MOD;
	}
	return dp[H][W];
}

int main(int argc, char** argv) {
	bool quick = argc > 1;
	init();
	rep(it,0,30000) {
		int H = (int)rnd(0, 8), W = (int)rnd(0, 8);
		int k = (int)rnd(0, 12);
		if (it % 9 == 0) k = 0;
		vector<pii> b;
		rep(i,0,k) b.push_back({(int)rnd(-2, H + 2), (int)rnd(-2, W + 2)});
		if (it % 5 == 0 && k) b.push_back(b[0]); // duplicate
		if (it % 17 == 0) b.push_back({0, 0});
		if (it % 19 == 0) b.push_back({H, W});
		shuffle(all(b), rng);
		ll e = brute(H, W, b);
		assert(gridPaths(H, W, b) == e);
		vector<pii> bt; // transpose
		for (auto [x, y] : b) bt.push_back({y, x});
		assert(gridPaths(W, H, bt) == e);
	}
	// big grid vs DP with mod (values exceed MOD)
	rep(it,0,20) {
		int H = (int)rnd(50, 300), W = (int)rnd(50, 300);
		vector<pii> b;
		rep(i,0,(int)rnd(0, 200)) b.push_back({(int)rnd(0, H), (int)rnd(0, W)});
		assert(gridPaths(H, W, b) == brute(H, W, b));
	}
	assert(gridPaths(0, 0, {}) == 1 && gridPaths(0, 0, {{0, 0}}) == 0);
	assert(gridPaths(0, 5, {}) == 1 && gridPaths(3, 0, {{1, 0}}) == 0);
	assert(gridPaths(2, 2, {}) == 6 && gridPaths(2, 2, {{1, 1}}) == 2);
	if (!quick) for (int H : {100000, 1000000}) {
		int W = H, k = 3000;
		vector<pii> b;
		rep(i,0,k) b.push_back({(int)rnd(0, H), (int)rnd(0, W)});
		auto t0 = chrono::steady_clock::now();
		ll r = gridPaths(H, W, b);
		double t = chrono::duration<double>(
			chrono::steady_clock::now() - t0).count();
		printf("H=W=%d k=%d: %.3fs (ans %lld)\n", H, k, t, r);
	}
	cout << "Tests passed!" << endl;
	return 0;
}
