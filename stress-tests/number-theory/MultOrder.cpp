#include "../utilities/template.h"
#include "../utilities/random.h"

#include "../../content/number-theory/MultOrder.h"

ull mulmod128(ull a, ull b, ull m) { return (ull)((__uint128_t)a * b % m); }
ull pw128(ull b, ull e, ull m) {
	ull r = 1 % m; b %= m;
	for (; e; e >>= 1, b = mulmod128(b, b, m))
		if (e & 1) r = mulmod128(r, b, m);
	return r;
}

// order check with independent arithmetic: a^o = 1, a^(o/p) != 1
void checkOrder(ull a, ull m, ull o) {
	assert(o >= 1 && pw128(a, o, m) == 1 % m);
	ull x = o;
	for (ull p = 2; p * p <= x; p++) if (x % p == 0) {
		while (x % p == 0) x /= p;
		assert(m == 1 || pw128(a, o / p, m) != 1);
	}
	if (x > 1 && m > 1) assert(pw128(a, o / x, m) != 1);
}

int main(int argc, char** argv) {
	bool quick = argc > 1;
	int M = quick ? 300 : 2000;
	// brute: all m <= M, all a coprime
	rep(m,1,M + 1) {
		ull lam = 0, phi = 0;
		rep(a,0,m) if (__gcd(a, m) == 1) {
			phi++;
			ull o = 1, x = (ull)a % m;
			if (m > 1) for (; x != 1; o++) x = x * (ull)a % m;
			assert(multOrder((ull)a, (ull)m) == o);
			// larger representative of the same residue
			assert(multOrder((ull)a + (ull)m * 12345, (ull)m) == o);
			lam = max(lam, o);
		}
		assert(carmichael((ull)m) == lam);
	}
	cout << "brute m<=" << M << " ok" << endl;
	// known values
	assert(multOrder(2, 1000000007) == 500000003);
	assert(multOrder(3, 998244353) == 998244352);
	assert(multOrder(10, 7) == 6 && multOrder(10, 13) == 6);
	assert(multOrder(2, 1) == 1 && carmichael(1) == 1);
	assert(carmichael(8) == 2 && carmichael(16) == 4 && carmichael(4) == 2);
	assert(carmichael(561) == 80 && carmichael(1ULL << 62) == 1ULL << 60);
	assert(carmichael(1000000007ULL * 998244353) == 499122178994733056ULL);
	// random big m built from known primes (prime powers, 2^k, ...)
	srand(5);
	vector<ull> ps = {2, 3, 5, 7, 11, 13, 1000003, 999999937,
		1000000007, 998244353, 4294967291ULL, 1000000000039ULL};
	auto t0 = clock(); int done = 0;
	rep(it,0,quick ? 200 : 3000) {
		ull m = 1;
		while (true) {
			ull p = ps[randRange(sz(ps))];
			if ((__uint128_t)m * p > (ull)1e18) break;
			m *= p;
		}
		ull a = randRange((uint64_t)m);
		if (__gcd(a, m) != 1) continue;
		ull o = multOrder(a, m);
		assert(carmichael(m) % o == 0);
		vector<ull> fo = factor(o);
		assert(pw128(a, o, m) == 1);
		sort(all(fo)); fo.erase(unique(all(fo)), fo.end());
		for (ull p : fo) assert(pw128(a, o / p, m) != 1);
		done++;
	}
	// random m up to 1e18 (any factorization)
	rep(it,0,quick ? 100 : 2000) {
		ull m = randRange((uint64_t)1, (uint64_t)1e18 + 1);
		ull a = randRange((uint64_t)m);
		if (__gcd(a, m) != 1) continue;
		ull o = multOrder(a, m);
		assert(pw128(a, o, m) == 1 % m);
		auto fo = factor(o);
		ull prod = 1;
		for (ull p : fo) assert(isPrime(p)), prod *= p;
		assert(prod == o);
		sort(all(fo)); fo.erase(unique(all(fo)), fo.end());
		for (ull p : fo) assert(pw128(a, o / p, m) != 1);
		done++;
	}
	// small-order sanity with brute trial division of o (o < 1e12)
	rep(it,0,quick ? 100 : 2000) {
		ull m = randRange((uint64_t)2, (uint64_t)1000000);
		m = m * randRange((uint64_t)1, (uint64_t)1000000);
		ull a = randRange((uint64_t)m);
		if (__gcd(a, m) != 1) continue;
		checkOrder(a, m, multOrder(a, m));
		done++;
	}
	cout << done << " big checks ok, " << (double)(clock() - t0) /
		CLOCKS_PER_SEC << "s" << endl;
	t0 = clock();
	ull x = 0;
	rep(it,0,1000) {
		ull m = randRange((uint64_t)1e17, (uint64_t)1e18) | 1;
		x ^= multOrder(2, m);
	}
	cout << "1000 random odd m~1e18: " << (double)(clock() - t0) /
		CLOCKS_PER_SEC << "s " << x % 2 << endl;
	t0 = clock();
	rep(it,0,1000) { // m = p*q, p,q ~1e9 primes: hardest factorization
		ull p, q;
		do p = randRange((uint64_t)5e8, (uint64_t)1e9); while (!isPrime(p));
		do q = randRange((uint64_t)5e8, (uint64_t)1e9); while (!isPrime(q));
		x ^= multOrder(3, p * q);
	}
	cout << "1000 semiprimes ~1e18: " << (double)(clock() - t0) /
		CLOCKS_PER_SEC << "s " << x % 2 << endl;
	cout << "Tests passed!" << endl;
	return 0;
}
