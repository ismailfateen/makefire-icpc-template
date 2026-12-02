#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/ChromaticNumber.h"

int brute(vi& adj) {
	int n = sz(adj);
	rep(k,0,n + 1) {
		vi c(n, -1);
		function<bool(int)> go = [&](int v) {
			if (v == n) return true;
			rep(x,0,k) {
				bool ok = 1;
				rep(u,0,v) if ((adj[v] >> u & 1) && c[u] == x) ok = 0;
				if (ok) { c[v] = x; if (go(v + 1)) return true; }
			}
			return false;
		};
		if (go(0)) return k;
	}
	return -1;
}

int main() {
	rep(it,0,5000) {
		int n = (int)rnd(0, 10), pr = (int)rnd(0, 100);
		vi adj(n);
		rep(i,0,n) rep(j,0,i) if (rnd(0, 99) < pr) adj[i] |= 1 << j, adj[j] |= 1 << i;
		assert(chromaticNumber(adj) == brute(adj));
	}
	{
		int n = 23;
		vi adj(n);
		rep(i,0,n) rep(j,0,i) if (rnd(0, 1)) adj[i] |= 1 << j, adj[j] |= 1 << i;
		cout << chromaticNumber(adj) << endl;
		vi K(n);
		rep(i,0,n) K[i] = ((1 << n) - 1) ^ (1 << i);
		assert(chromaticNumber(K) == n);
	}
	cout << "OK" << endl;
}
