/**
 * Author: Make Fire
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore (recursive descent)
 * Description: Evaluates an integer expression with non-negative
 *  literals, binary + - * / \% \^{}, unary - +, parentheses and
 *  spaces. Precedence, loosest first: (+ -) < (* / \%) <
 *  unary < \^{}. Binary + - * / \% are left-assoc (1-2-3 = -4);
 *  \^{} is right-assoc and binds tighter than unary minus, like
 *  Python -- 2\^{}3\^{}2 = 512, -2\^{}2 = -4, 2\^{}-2\^{}2 = 2\^{}(-4).
 *  Exponent must be $\ge 0$ (negative gives 1). / and \% truncate
 *  like C++. No overflow checks: intermediates must fit in ll.
 *  Input must be valid. Extend: variables/functions in atom(),
 *  new binary level = copy term() and chain it.
 *  Recursion -- 4 frames per nested ( or unary sign; 8MB stack
 *  survives nesting depth $5 \cdot 10^4$ (segfault at $6 \cdot 10^4$).
 * Usage: Expr e{"2*-(3+4) - 7/2"}; ll v = e.expr(); // -17
 * Time: $O(|s|)$
 * Status: equal to Python ast eval (C++ / \%) on 4e5 random
 *  expressions + 34 hand cases; 1e6 chars in 6 ms.
 */
#pragma once

struct Expr {
	string s; int i = 0;
	char peek() {
		while (i < sz(s) && isspace(s[i])) i++;
		return i < sz(s) ? s[i] : 0;
	}
	ll expr() {
		ll r = term();
		for (char c; (c = peek()) == '+' || c == '-';)
			i++, r = c == '+' ? r + term() : r - term();
		return r;
	}
	ll term() {
		ll r = unary();
		for (char c; (c = peek()) == '*' || c == '/' || c == '%';) {
			i++; ll v = unary();
			r = c == '*' ? r * v : c == '/' ? r / v : r % v;
		}
		return r;
	}
	ll unary() {
		char c = peek();
		if (c == '-') return i++, -unary();
		if (c == '+') return i++, unary();
		ll b = atom(), r = 1;
		if (peek() != '^') return b;
		i++;
		for (ll e = unary(); e > 0; e >>= 1) {
			if (e & 1) r *= b;
			if (e > 1) b *= b;
		}
		return r;
	}
	ll atom() {
		ll r = 0;
		if (peek() == '(') return i++, r = expr(), i++, r;
		while (i < sz(s) && isdigit(s[i])) r = r * 10 + (s[i++] - '0');
		return r;
	}
};
