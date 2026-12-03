#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/graph/FloydWarshall.h"

typedef __int128 L;
struct E { int a, b; ll w; };

// Bellman-Ford from s: inf / -inf / exact (in __int128)
vector<ll> bf(int n, vector<E>& ed, int s) {
	const L BIG = (L)1 << 100;
	vector<L> d(n, BIG); d[s] = 0;
	rep(it, 0, n) for (E e : ed) if (d[e.a] != BIG) d[e.b] = min(d[e.b], d[e.a] + e.w);
	vector<bool> neg(n);
	rep(it, 0, n + 1) for (E e : ed) if (d[e.a] != BIG)
		if (neg[e.a] || d[e.a] + e.w < d[e.b]) neg[e.b] = 1, d[e.b] = min(d[e.b], d[e.a] + e.w);
	vector<ll> r(n);
	rep(v, 0, n) r[v] = d[v] == BIG ? inf : neg[v] ? -inf : (ll)d[v];
	return r;
}

int main() {
	srand(1234);
	ll cntNeg = 0, cntInf = 0;
	rep(it, 0, 60000) {
		int n = randIncl(1, 8), m = randIncl(0, 20);
		ll W = it % 3 == 0 ? (ll)1e17 : randIncl(1, 6);
		int negBias = randIncl(0, 3);
		vector<E> ed;
		vector<vector<ll>> M(n, vector<ll>(n, inf));
		rep(i, 0, m) {
			int a = randRange(n), b = randRange(n); // self-loops, multi-edges
			ll w = randIncl((int64_t)-W, (int64_t)W);
			if (negBias == 0 && w < 0) w = -w; // all non-negative sometimes
			ed.push_back({a, b, w});
			M[a][b] = min(M[a][b], w);
		}
		floydWarshall(M);
		rep(s, 0, n) {
			auto r = bf(n, ed, s);
			if (r != M[s]) {
				cout << "FAIL n=" << n << " s=" << s << endl;
				return 1;
			}
			for (ll x : r) cntNeg += x == -inf, cntInf += x == inf;
		}
	}
	cout << "brute ok, -inf entries " << cntNeg << ", inf " << cntInf << endl;
	{
		int n = 500;
		vector<vector<ll>> M(n, vector<ll>(n, inf));
		rep(i, 0, n) rep(j, 0, n) if (randRange(2)) M[i][j] = randIncl(0, 1000000);
		auto t0 = clock();
		floydWarshall(M);
		cout << "n=500 " << (double)(clock() - t0) / CLOCKS_PER_SEC << "s" << endl;
	}
	cout << "Tests passed!" << endl;
}
