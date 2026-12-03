// Helper for NTFacts_check.py: pi(10^k) by sieve (k <= 9) and by
// PrimeCounting.h (k <= 12), plus max prime gaps below 10^k (k <= 9).
#include <bits/stdc++.h>
using namespace std;
#define rep(i, a, b) for (int i = a; i < (b); ++i)
typedef long long ll;
#include "../../content/number-theory/PrimeCounting.h"

int main() {
	const ll N = 1000000000;
	ll S = 31623;
	vector<int> small;
	{
		vector<char> c(S + 1, 0);
		for (ll i = 2; i <= S; i++) if (!c[i]) {
			small.push_back(i);
			for (ll j = i * i; j <= S; j += i) c[j] = 1;
		}
	}
	const ll B = 1 << 22;
	vector<char> seg(B);
	ll cnt = 0, last = 0, maxgap = 0, gapat = 0, nextp = 1000;
	for (ll lo = 2; lo < N; lo += B) {
		ll hi = min(N, lo + B);
		fill(seg.begin(), seg.end(), 0);
		for (ll p : small) {
			if (p * p >= hi) break;
			ll st = max(p * p, (lo + p - 1) / p * p);
			for (ll j = st; j < hi; j += p) seg[j - lo] = 1;
		}
		for (ll x = lo; x < hi; x++) if (!seg[x - lo]) {
			while (x >= nextp) {
				printf("sieve %lld %lld %lld %lld\n", nextp, cnt, maxgap, gapat);
				nextp *= 10;
			}
			cnt++;
			if (last && x - last > maxgap) maxgap = x - last, gapat = last;
			last = x;
		}
	}
	printf("sieve %lld %lld %lld %lld\n", nextp, cnt, maxgap, gapat);
	for (ll n = 1000; n <= (ll)1e12; n *= 10) printf("lucy %lld %lld\n", n, primePi(n));
}
