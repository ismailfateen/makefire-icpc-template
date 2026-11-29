/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Arbitrary precision NON-NEGATIVE integer, base $10^9$, little endian, zero = empty.
 *  a - b requires $a \ge b$ (track a sign yourself if needed). div(v, rem) divides by
 *  $1 \le v \le 9 \cdot 10^9$. Construct from ll or decimal string (no sign, leading zeros ok).
 * Usage: Big a("123456789012345678901234567890"), b(42);
 *  ll rem; Big q = (a * b + 1).div(7, rem); cout << q << ' ' << (b < a) << endl;
 * Time: + - O(n), * O(n m), div O(n) for n digits/9
 * Status: stress-tested against __int128 and Python
 */
#pragma once

struct Big {
	static const ll B = 1e9; vector<ll> d;
	Big(ll v = 0) { for (; v; v /= B) d.push_back(v % B); }
	Big(const string& s) {
		for (int i = sz(s); i > 0; i -= 9) {
			int j = max(0, i - 9);
			d.push_back(stoll(s.substr(j, i - j)));
		}
		trim();
	}
	void trim() { while (sz(d) && !d.back()) d.pop_back(); }
	bool operator<(const Big& o) const {
		if (sz(d) != sz(o.d)) return sz(d) < sz(o.d);
		return lexicographical_compare(d.rbegin(), d.rend(), o.d.rbegin(), o.d.rend());
	}
	bool operator==(const Big& o) const { return d == o.d; }
	Big operator+(const Big& o) const {
		Big r; ll c = 0;
		for (int i = 0; i < max(sz(d), sz(o.d)) || c; i++) {
			c += (i < sz(d) ? d[i] : 0) + (i < sz(o.d) ? o.d[i] : 0);
			r.d.push_back(c % B); c /= B;
		}
		return r;
	}
	Big operator-(const Big& o) const {
		Big r = *this; ll c = 0;
		rep(i,0,sz(d)) {
			r.d[i] -= c + (i < sz(o.d) ? o.d[i] : 0);
			if ((c = r.d[i] < 0)) r.d[i] += B;
		}
		r.trim(); return r;
	}
	Big operator*(const Big& o) const {
		Big r; r.d.assign(sz(d) + sz(o.d), 0);
		rep(i,0,sz(d)) {
			ll c = 0;
			for (int j = 0; j < sz(o.d) || c; j++) {
				c += r.d[i+j] + (j < sz(o.d) ? d[i] * o.d[j] : 0);
				r.d[i+j] = c % B; c /= B;
			}
		}
		r.trim(); return r;
	}
	Big div(ll v, ll& rem) const {
		Big r = *this; rem = 0;
		for (int i = sz(d) - 1; i >= 0; i--) {
			ll c = d[i] + rem * B;
			r.d[i] = c / v; rem = c % v;
		}
		r.trim(); return r;
	}
	friend ostream& operator<<(ostream& os, const Big& a) {
		if (a.d.empty()) return os << 0;
		os << a.d.back();
		for (int i = sz(a.d) - 2; i >= 0; i--) {
			string s = to_string(a.d[i]);
			os << string(9 - sz(s), '0') << s;
		}
		return os;
	}
};
