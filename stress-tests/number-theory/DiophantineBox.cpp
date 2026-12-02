#include "../utilities/template.h"
mt19937_64 rng(12345);
ll rnd(ll a, ll b) { return uniform_int_distribution<ll>(a, b)(rng); }
#include "../../content/number-theory/DiophantineBox.h"

int main() {
	int cases = 0;
	rep(it,0,200000) {
		int V = it % 3 == 0 ? 3 : 12;
		ll a = rnd(-V, V), b = rnd(-V, V), c = rnd(-40, 40);
		ll x1 = rnd(-15, 15), x2 = rnd(x1 - 2, 15);
		ll y1 = rnd(-15, 15), y2 = rnd(y1 - 2, 15);
		ll cnt = 0, mx = LLONG_MAX;
		for (ll x = x1; x <= x2; x++) for (ll y = y1; y <= y2; y++)
			if (a * x + b * y == c) cnt++, mx = min(mx, x);
		ll x = 1e9, y = 1e9;
		ll n = diophBox(a, b, c, x1, x2, y1, y2, x, y);
		assert(n == cnt);
		if (n) {
			assert(x1 <= x && x <= x2 && y1 <= y && y <= y2);
			assert(a * x + b * y == c);
			ll g = __gcd(llabs(a), llabs(b));
			if (g && b / g > 0) assert(x == mx);
		}
		cases++;
	}
	// large values: compare count with enumeration along the line
	rep(it,0,20000) {
		ll a = rnd(-(ll)1e18, (ll)1e18), b = rnd(-(ll)1e18, (ll)1e18);
		if (it % 2) a = rnd(-1000, 1000), b = rnd(-1000, 1000);
		ll g0 = __gcd(llabs(a), llabs(b));
		if (!g0 || !b) continue;
		ll x0 = rnd(-(ll)1e15, (ll)1e15) / max(1LL, llabs(b)) ;
		ll y0 = rnd(-(ll)1e15, (ll)1e15) / max(1LL, llabs(a));
		__int128 C = (__int128)a * x0 + (__int128)b * y0;
		if (C > (ll)1e18 || C < -(ll)1e18) continue;
		ll c = (ll)C;
		ll dx = b / g0, dy = -a / g0, K = rnd(0, 5);
		ll x1 = x0 - rnd(0, 3) * llabs(dx) - rnd(0, 1), x2 = x0 + K * llabs(dx);
		ll y1 = -(ll)2e18, y2 = (ll)2e18;
		ll x, y, n = diophBox(a, b, c, x1, x2, y1, y2, x, y);
		ll cnt = 0;
		rep(k,-20,21) { __int128 xx = (__int128)x0 + (__int128)k * dx;
			__int128 yy = (__int128)y0 + (__int128)k * dy;
			if (xx >= x1 && xx <= x2 && yy >= y1 && yy <= y2) cnt++; }
		assert(n == cnt && n > 0);
		assert((__int128)a * x + (__int128)b * y == c);
		assert(x1 <= x && x <= x2);
		cases++;
	}
	ll x, y;
	assert(diophBox(2, 3, 12, 0, 9, 0, 9, x, y) == 3 && x == 0 && y == 4);
	assert(diophBox(0, 0, 0, 1, 3, 1, 2, x, y) == 6);
	assert(diophBox(0, 0, 1, 1, 3, 1, 2, x, y) == 0);
	printf("cases %d OK\n", cases);
}
