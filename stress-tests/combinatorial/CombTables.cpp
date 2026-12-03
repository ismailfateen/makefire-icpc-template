#include "../utilities/template.h"

#include "../../content/combinatorial/CombTables.h"

const ll MDS[] = {1000000007, 998244353, 2147483647, 13, 2};

ll smod(const string& s, ll md) {
	ll r = 0;
	for (char c : s) r = (r * 10 + (c - '0')) % md;
	return r;
}

// brute: enumerate set partitions (restricted growth strings)
void setParts(int n, vector<vl>& S) {
	S.assign(n + 1, vl(n + 1, 0));
	rep(m,0,n+1) {
		vi a(m);
		function<void(int, int)> go = [&](int i, int mx) {
			if (i == m) { S[m][mx]++; return; }
			rep(v,0,mx+1) a[i] = v, go(i + 1, max(mx, v + 1));
		};
		go(0, 0);
	}
}

// brute partitions: count all / distinct / odd parts
void intParts(int n, vl& all_, vl& dis, vl& odd) {
	all_.assign(n + 1, 0), dis = odd = all_;
	rep(m,0,n+1) {
		function<void(int, int, bool, bool)> go =
			[&](int rest, int mx, bool d, bool o) {
			if (!rest) { all_[m]++; dis[m] += d; odd[m] += o; return; }
			for (int x = min(rest, mx); x >= 1; x--)
				go(rest - x, x, d && x < mx, o && (x & 1));
		};
		go(m, m + 1, true, true);
	}
}

int main() {
	// ---- brute force: permutations
	const int PN = 9;
	vector<vl> cyc(PN + 1, vl(PN + 1)), asc = cyc;
	vl der(PN + 1);
	rep(n,0,PN+1) {
		vi p(n); iota(all(p), 0);
		do {
			int c = 0, a = 0, fix = 0;
			vector<bool> seen(n);
			rep(i,0,n) if (!seen[i]) {
				c++;
				for (int j = i; !seen[j]; j = p[j]) seen[j] = 1;
			}
			rep(i,0,n-1) a += p[i] < p[i+1];
			rep(i,0,n) fix += p[i] == i;
			cyc[n][c]++, asc[n][a]++, der[n] += !fix;
		} while (next_permutation(all(p)));
	}
	vector<vl> S2; setParts(11, S2);
	vl pa, pd, po; intParts(45, pa, pd, po);
	vl cat(13);
	rep(n,0,13) rep(m,0,1<<(2*n)) {
		int b = 0; bool ok = 1;
		rep(i,0,2*n) { b += m >> i & 1 ? 1 : -1; ok &= b >= 0; }
		cat[n] += ok && !b;
	}
	for (ll md : MDS) {
		auto c1 = stirling1(PN, md), e = eulerian(PN, md);
		vl D = derange(PN, md);
		rep(n,0,PN+1) {
			assert(D[n] == der[n] % md);
			rep(k,0,n+1) {
				assert(c1[n][k] == cyc[n][k] % md);
				assert(e[n][k] == asc[n][k] % md);
			}
		}
		auto s2 = stirling2(11, md); vl B = bell(11, md);
		rep(n,0,12) {
			ll t = 0;
			rep(k,0,n+1) assert(s2[n][k] == S2[n][k] % md),
				t += S2[n][k];
			assert(B[n] == t % md);
		}
		vl p = partitions(45, md), q = distinctParts(45, md);
		rep(n,0,46) assert(p[n] == pa[n] % md),
			assert(q[n] == pd[n] % md), assert(q[n] == po[n] % md);
		if (md > 14) {
			vl C = catalan(12, md);
			rep(n,0,13) assert(C[n] == cat[n] % md);
		}
	}
	// degenerate n = 0, 1
	for (ll md : MDS) {
		assert(stirling1(0, md) == vvl{{1}});
		assert(stirling2(0, md) == vvl{{1}});
		assert(eulerian(0, md) == vvl{{1}});
		assert(bell(0, md) == vl{1} && partitions(0, md) == vl{1});
		assert(distinctParts(0, md) == vl{1} && derange(0, md) == vl{1});
		assert(derange(1, md) == vl({1, 0}));
		assert(distinctParts(1, md) == vl({1, 1}));
		assert(partitions(1, md) == vl({1, 1}));
		if (md > 3) assert(catalan(0, md) == vl{1}),
			assert(catalan(1, md) == vl({1, 1}));
	}
	puts("brute ok");

	// ---- published values (OEIS)
	vector<string> bellV = {"1", "1", "2", "5", "15", "52", "203", "877",
		"4140", "21147", "115975", "678570", "4213597", "27644437",
		"190899322", "1382958545", "10480142147", "82864869804",
		"682076806159", "5832742205057", "51724158235372",
		"474869816156751", "4506715738447323", "44152005855084346",
		"445958869294805289", "4638590332229999353"};
	vector<ll> partV = {1, 1, 2, 3, 5, 7, 11, 15, 22, 30, 42, 56, 77,
		101, 135, 176, 231, 297, 385, 490, 627, 792, 1002, 1255, 1575,
		1958, 2436, 3010, 3718, 4565, 5604, 6842, 8349, 10143, 12310,
		14883, 17977, 21637, 26015, 31185, 37338, 44583, 53174, 63261,
		75175, 89134, 105558, 124754, 147273, 173525};
	vector<ll> distV = {1, 1, 1, 2, 2, 3, 4, 5, 6, 8, 10, 12, 15, 18,
		22, 27, 32, 38, 46, 54, 64, 76, 89, 104, 122, 142, 165, 192,
		222, 256, 296};
	vector<ll> derV = {1, 0, 1, 2, 9, 44, 265, 1854, 14833, 133496,
		1334961, 14684570, 176214841, 2290792932, 32071101049,
		481066515734, 7697064251745, 130850092279664,
		2355301661033953, 44750731559645106, 895014631192902121};
	vector<ll> catV = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796,
		58786, 208012, 742900, 2674440, 9694845, 35357670, 129644790,
		477638700, 1767263190, 6564120420};
	vector<ll> s1r8 = {0, 5040, 13068, 13132, 6769, 1960, 322, 28, 1};
	vector<ll> s1r10 = {0, 362880, 1026576, 1172700, 723680, 269325,
		63273, 9450, 870, 45, 1};
	vector<ll> s2r10 = {0, 1, 511, 9330, 34105, 42525, 22827, 5880, 750,
		45, 1};
	vector<ll> eu8 = {1, 247, 4293, 15619, 15619, 4293, 247, 1, 0};
	vector<ll> eu10 = {1, 1013, 47840, 455192, 1310354, 1310354, 455192,
		47840, 1013, 1, 0};
	for (ll md : MDS) {
		vl B = bell(25, md), p = partitions(1000, md);
		vl q = distinctParts(100, md), D = derange(20, md);
		rep(i,0,26) assert(B[i] == smod(bellV[i], md));
		rep(i,0,50) assert(p[i] == partV[i] % md);
		assert(p[100] == 190569292 % md);
		assert(p[200] == 3972999029388 % md);
		assert(p[1000] == smod("24061467864032622473692149727991", md));
		rep(i,0,31) assert(q[i] == distV[i] % md);
		assert(q[100] == 444793 % md);
		rep(i,0,21) assert(D[i] == derV[i] % md);
		if (md > 100) {
			vl C = catalan(35, md);
			rep(i,0,21) assert(C[i] == catV[i] % md);
			assert(C[30] == 3814986502092304 % md);
			assert(C[35] == 3116285494907301262 % md);
		}
		auto c1 = stirling1(10, md), s2 = stirling2(10, md);
		auto e = eulerian(10, md);
		rep(k,0,9) assert(c1[8][k] == s1r8[k] % md),
			assert(e[8][k] == eu8[k] % md);
		rep(k,0,11) assert(c1[10][k] == s1r10[k] % md),
			assert(s2[10][k] == s2r10[k] % md),
			assert(e[10][k] == eu10[k] % md);
	}
	puts("OEIS ok");

	// ---- identities, larger n
	for (ll md : {1000000007LL, 998244353LL}) {
		int n = 3000;
		vl p = partitions(n, md), dp(n + 1), q = distinctParts(n, md);
		vl qo(n + 1), qd(n + 1);
		dp[0] = qo[0] = qd[0] = 1;
		rep(k,1,n+1) rep(i,k,n+1) dp[i] = (dp[i] + dp[i-k]) % md;
		for (int k = 1; k <= n; k += 2)
			rep(i,k,n+1) qo[i] = (qo[i] + qo[i-k]) % md;
		rep(k,1,n+1) for (int i = n; i >= k; i--)
			qd[i] = (qd[i] + qd[i-k]) % md;
		assert(p == dp && q == qo && q == qd);
		int m = 400;
		auto c1 = stirling1(m, md), s2 = stirling2(m, md);
		auto e = eulerian(m, md);
		vl B = bell(m, md), D = derange(m, md), C = catalan(2 * m, md);
		vvl bin(2 * m + 2, vl(2 * m + 2));
		rep(i,0,2*m+2) {
			bin[i][0] = 1;
			rep(j,1,i+1) bin[i][j] = (bin[i-1][j-1] + bin[i-1][j]) % md;
		}
		ll f = 1;
		rep(i,0,m+1) {
			if (i) f = f * i % md;
			ll a = 0, b = 0, c = 0;
			rep(k,0,i+1) a += c1[i][k], b += s2[i][k], c += e[i][k];
			assert(a % md == f && b % md == B[i]);
			assert(c % md == (i ? f : 1));
			// B(i+1) = sum C(i,k) B(k)
			if (i < m) {
				ll t = 0;
				rep(k,0,i+1) t = (t + bin[i][k] * B[k]) % md;
				assert(t == B[i+1]);
			}
			// D(i) = sum (-1)^k i!/k! = sum (-1)^k C(i,k) (i-k)!
			ll d = 0, g = 1;
			for (int k = i; k >= 0; k--) {
				d = (d + (k & 1 ? md - 1 : 1) * bin[i][k] % md * g) % md;
				g = g * (i - k + 1) % md;
			}
			assert(d == D[i]);
		}
		rep(i,0,m+1) assert(C[i] ==
			(bin[2*i][i] - (i ? bin[2*i][i+1] : 0) + md) % md);
		// stirling inverse matrices: sum_k S(n,k)(-1)^(k-j)c(k,j)=[n==j]
		rep(i,0,60) rep(j,0,i+1) {
			ll t = 0;
			rep(k,j,i+1) t = (t + s2[i][k] * c1[k][j] % md *
				((k - j) & 1 ? md - 1 : 1)) % md;
			assert(t == (i == j));
		}
		// Worpitzky: x^n = sum_k E(n,k) C(x+k, n)
		rep(i,1,40) rep(x,0,30) {
			ll t = 0, pw = 1;
			rep(k,0,i) t = (t + e[i][k] * bin[x+k][i]) % md;
			rep(k,0,i) pw = pw * x % md;
			assert(t == pw);
		}
	}
	// Touchard: B(p+n) = B(n) + B(n+1) mod p
	for (ll pr : {2, 3, 5, 7, 13, 101}) {
		vl B = bell(500, pr);
		rep(i,0,500-pr) assert(B[i+pr] == (B[i] + B[i+1]) % pr);
	}
	puts("identities ok");

	// ---- timing
	ll md = 998244353;
	auto t0 = clock();
	vl p = partitions(100000, md);
	printf("partitions(1e5): %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	t0 = clock();
	p = partitions(1000000, md);
	printf("partitions(1e6): %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	t0 = clock();
	vl q = distinctParts(100000, md);
	printf("distinctParts(1e5): %.3fs\n",
		double(clock() - t0) / CLOCKS_PER_SEC);
	t0 = clock();
	auto s = stirling2(5000, md);
	auto s1 = stirling1(5000, md);
	printf("stirling1+2(5000): %.3fs\n",
		double(clock() - t0) / CLOCKS_PER_SEC);
	t0 = clock();
	vl B = bell(5000, md);
	ll t = 0;
	rep(k,0,5001) t += s[5000][k];
	assert(t % md == B[5000]);
	printf("bell(5000): %.3fs\n", double(clock() - t0) / CLOCKS_PER_SEC);
	t0 = clock();
	vl C = catalan(10000000, md), D = derange(10000000, md);
	printf("catalan+derange(1e7): %.3fs\n",
		double(clock() - t0) / CLOCKS_PER_SEC);
	puts("Tests passed!");
}
