// Generator for stress.sh: ./gen <seed>. Vertices 1-indexed. Keep n small for brute.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
mt19937_64 rng;
ll rnd(ll l, ll r) { return uniform_int_distribution<ll>(l, r)(rng); } // in [l, r]
vector<ll> arr(int n, ll l, ll r) { vector<ll> a(n); for (auto& x : a) x = rnd(l, r); return a; }
vector<int> perm(int n) { // random permutation of 1..n
	vector<int> p(n); iota(p.begin(), p.end(), 1); shuffle(p.begin(), p.end(), rng); return p;
}
vector<pair<int,int>> tree(int n) { // random labels, random edge directions
	vector<int> p = perm(n); vector<pair<int,int>> e;
	for (int i = 1; i < n; i++) e.push_back({p[rnd(0, i-1)], p[i]});
	for (auto& [a, b] : e) if (rnd(0, 1)) swap(a, b);
	shuffle(e.begin(), e.end(), rng); return e;
}
vector<pair<int,int>> graph(int n, int m) { // connected, simple, n-1 <= m <= n(n-1)/2
	auto e = tree(n); set<pair<int,int>> s;
	for (auto [a, b] : e) s.insert(minmax(a, b));
	while ((int)e.size() < m) {
		int a = rnd(1, n), b = rnd(1, n);
		if (a != b && s.insert(minmax(a, b)).second) e.push_back({a, b});
	}
	shuffle(e.begin(), e.end(), rng); return e;
}
string str(int n, char lo = 'a', char hi = 'c') {
	string s(n, ' '); for (auto& c : s) c = rnd(lo, hi); return s;
}
int main(int, char** argv) {
	rng.seed(atoll(argv[1]));
	int n = rnd(1, 8), m = rnd(n - 1, n * (n - 1) / 2);
	cout << n << ' ' << m << '\n';
	for (ll x : arr(n, -10, 10)) cout << x << ' ';
	cout << '\n';
	for (auto [a, b] : graph(n, m)) cout << a << ' ' << b << '\n';
	cout << str(n) << '\n';
}
