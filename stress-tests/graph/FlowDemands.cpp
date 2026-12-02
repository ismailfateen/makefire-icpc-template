#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/graph/FlowDemands.h"

int n, m;
vector<array<ll, 4>> E;
// returns {feasible, min val, max val} for given s,t (s=-1: circulation)
array<ll, 3> brute(int s, int t) {
	vector<ll> f(m);
	ll lo = LLONG_MAX, hi = LLONG_MIN; bool any = 0;
	auto go = [&](int i, auto& self) -> void {
		if (i == m) {
			vector<ll> b(n);
			rep(j,0,m) b[E[j][0]] -= f[j], b[E[j][1]] += f[j];
			rep(v,0,n) if (v != s && v != t && b[v]) return;
			ll val = s >= 0 ? -b[s] : 0;
			if (s >= 0 && b[t] != val) return;
			any = 1; lo = min(lo, val); hi = max(hi, val);
			return;
		}
		for (f[i] = E[i][2]; f[i] <= E[i][3]; f[i]++) self(i + 1, self);
	};
	go(0, go);
	return {any, lo, hi};
}

bool check(int s, int t, ll val, vector<ll>& fl) {
	if (sz(fl) != m) return 0;
	vector<ll> b(n);
	rep(j,0,m) {
		if (fl[j] < E[j][2] || fl[j] > E[j][3]) return 0;
		b[E[j][0]] -= fl[j], b[E[j][1]] += fl[j];
	}
	rep(v,0,n) if (v != s && v != t && b[v]) return 0;
	if (s >= 0 && (-b[s] != val || b[t] != val)) return 0;
	return 1;
}

int main() {
	int feas = 0;
	rep(it,0,30000) {
		n = (int)rnd(1, 5); m = (int)rnd(0, 6);
		E.clear();
		rep(i,0,m) {
			ll lo = rnd(0, 2), hi = lo + rnd(0, 2);
			if (rnd(0, 3) == 0) lo = 0;
			E.push_back({rnd(0, n - 1), rnd(0, n - 1), lo, hi});
		}
		{
			auto [ok, a, b] = brute(-1, -1);
			auto [v, fl] = boundedFlow(n, E);
			assert(ok == (v != LLONG_MIN));
			if (ok) assert(v == 0 && check(-1, -1, 0, fl));
		}
		if (n >= 2) {
			int s = (int)rnd(0, n - 1), t = (int)rnd(0, n - 1);
			if (s == t) continue;
			auto [ok, a, b] = brute(s, t);
			auto E2 = E;
			auto [v1, f1] = boundedFlow(n, E, s, t, 1);
			auto [v0, f0] = boundedFlow(n, E2, s, t, 0);
			assert(ok == (v1 != LLONG_MIN) && ok == (v0 != LLONG_MIN));
			if (ok) {
				feas++;
				assert(v1 == b && v0 == a);
				assert(check(s, t, v1, f1) && check(s, t, v0, f0));
			}
		}
	}
	// speed
	{
		n = 2000; E.clear();
		rep(i,0,20000) {
			ll lo = rnd(0, 5);
			E.push_back({rnd(0, n - 1), rnd(0, n - 1), lo, lo + rnd(0, 100)});
		}
		rep(i,1,n) E.push_back({0, i, 0, (ll)1e9}), E.push_back({i, n - 1, 0, (ll)1e9});
		auto [v, fl] = boundedFlow(n, E, 0, n - 1);
		assert(v != LLONG_MIN);
		m = sz(E);
		assert(check(0, n - 1, v, fl));
	}
	cout << "OK " << feas << endl;
}
