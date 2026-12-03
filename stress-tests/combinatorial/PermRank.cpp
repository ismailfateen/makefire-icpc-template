#include "../utilities/template.h"

#include "../../content/combinatorial/PermRank.h"

mt19937_64 rng(1);

int main() {
	// exhaustive: enumeration order of next_permutation
	rep(n,0,9) {
		vi p(n); iota(all(p), 0);
		ll k = 0;
		do {
			assert(permRank(p) == k);
			assert(permRank(p, 7) == k % 7);
			assert(kthPerm(n, k) == p);
			k++;
		} while (next_permutation(all(p)));
	}
	puts("exhaustive ok");
	ll f[21] = {1};
	rep(i,1,21) f[i] = f[i - 1] * i;
	rep(it,0,200000) {
		int n = rng() % 20 + 1;
		ll k = rng() % f[n];
		if (it % 10 == 0) k = f[n] - 1;
		if (it % 10 == 1) k = 0;
		vi p = kthPerm(n, k);
		vi s(p); sort(all(s));
		rep(i,0,n) assert(s[i] == i);
		assert(permRank(p) == k);
		ll md = rng() % 2000000000 + 1;
		assert(permRank(p, md) == k % md);
		// independent rank via O(n^2) Lehmer code with __int128
		__int128 r = 0;
		rep(i,0,n) {
			int c = 0;
			rep(j,i+1,n) c += p[j] < p[i];
			r += (__int128)c * f[n - 1 - i];
		}
		assert(r == k);
	}
	// large n: mod rank vs O(n^2) Lehmer mod
	const ll M = 1000000007;
	rep(it,0,300) {
		int n = rng() % 300 + 1;
		vi p(n); iota(all(p), 0); shuffle(all(p), rng);
		vector<ll> fm(n + 1, 1);
		rep(i,1,n+1) fm[i] = fm[i - 1] * i % M;
		ll r = 0;
		rep(i,0,n) {
			int c = 0;
			rep(j,i+1,n) c += p[j] < p[i];
			r = (r + c * fm[n - 1 - i]) % M;
		}
		assert(permRank(p, M) == r);
		// kth with n > 20: only the tail moves
		ll k = rng() % LLONG_MAX;
		vi q = kthPerm(n, k);
		if (n > 21) {
			rep(i,0,n-21) assert(q[i] == i);
			vi t(q.begin() + n - 21, q.end());
			for (int& x : t) x -= n - 21;
			assert(permRank(t) == k);
		}
	}
	puts("random ok");
	int n = 200000;
	vi p(n); iota(all(p), 0); shuffle(all(p), rng);
	auto t = clock();
	ll r = permRank(p, M);
	printf("n=2e5 rank: %.3fs (%lld)\n", double(clock() - t) / CLOCKS_PER_SEC, r);
	t = clock();
	vi q = kthPerm(n, 123456789012345678LL);
	printf("n=2e5 kth: %.3fs (%d)\n", double(clock() - t) / CLOCKS_PER_SEC, q[n-1]);
	puts("Tests passed");
}
