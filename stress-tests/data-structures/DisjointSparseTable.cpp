#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/data-structures/DisjointSparseTable.h"

const ll M = 1000000007;
typedef pair<ll, ll> Af; // x -> a*x + b; f(p, q) = apply p then q
Af comp(Af p, Af q) { return {p.first * q.first % M, (q.first * p.second + q.second) % M}; }

int main() {
	auto f = [](Af p, Af q) { return comp(p, q); };
	auto g = [](ll x, ll y) { return x + y; };
	rep(n,1,70) rep(it,0,10) {
		vector<Af> a(n); vector<ll> b(n);
		rep(i,0,n) a[i] = {rnd(0, M - 1), rnd(0, M - 1)}, b[i] = rnd(-1e9, 1e9);
		DisjointST<Af, decltype(f)> d(a, f);
		DisjointST<ll, decltype(g)> e(b, g);
		rep(l,0,n) {
			Af c = a[l]; ll s = b[l];
			rep(r,l+1,n+1) {
				assert(d.query(l, r) == c);
				assert(e.query(l, r) == s);
				if (r < n) c = comp(c, a[r]), s += b[r];
			}
		}
	}
	int n = 1 << 20; vector<ll> b(n);
	for (auto& x : b) x = rnd(0, 1e9);
	DisjointST<ll, decltype(g)> e(b, g);
	vector<ll> pre(n + 1);
	rep(i,0,n) pre[i + 1] = pre[i] + b[i];
	rep(q,0,1000000) {
		int l = (int)rnd(0, n - 1), r = (int)rnd(l + 1, n);
		assert(e.query(l, r) == pre[r] - pre[l]);
	}
	cout << "OK" << endl;
}
