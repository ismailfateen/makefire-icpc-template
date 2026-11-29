/**
 * Author: Make Fire
 * Date: 2026-11-29
 * License: CC0
 * Source: folklore
 * Description: Read / print signed \_\_int128 (cin/cout don't support it). Handles the
 *  full range including $-2^{127}$. Max is about $1.7 \cdot 10^{38}$.
 * Usage: lll x = read128(); cout << x * x << endl;
 *  string s = str128(x);
 * Time: O(\text{digits})
 * Status: stress-tested against brute force
 */
#pragma once

typedef __int128 lll;
string str128(lll x) {
	unsigned __int128 u = x < 0 ? -(unsigned __int128)x : x;
	string s;
	do s += char('0' + u % 10), u /= 10; while (u);
	if (x < 0) s += '-';
	return string(s.rbegin(), s.rend());
}
ostream& operator<<(ostream& os, lll x) { return os << str128(x); }
lll read128() { // reads one whitespace-separated token from cin
	string s; cin >> s;
	unsigned __int128 u = 0;
	for (char c : s) if (isdigit(c)) u = u * 10 + (c - '0');
	return s[0] == '-' ? (lll)-u : (lll)u;
}
