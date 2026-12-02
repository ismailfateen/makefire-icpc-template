/**
 * Author: David Rydh, Per Austrin
 * Date: 2003-03-16
 * Description: Real polynomial, a[i] = coefficient of $x^i$. p(x) evaluates it
 *  (Horner), p.diff() replaces p by its derivative, p.divroot(x0) replaces p by
 *  the quotient of p / (x - x0), dropping the remainder (exact if p(x0) = 0).
 *  Each operation is $O(\deg p)$.
 * Usage: Poly p{{2, -3, 1}}; double v = p(5); p.divroot(1); // p = x - 2
 */
#pragma once

struct Poly {
	vector<double> a;
	double operator()(double x) const {
		double val = 0;
		for (int i = sz(a); i--;) (val *= x) += a[i];
		return val;
	}
	void diff() {
		rep(i,1,sz(a)) a[i-1] = i*a[i];
		a.pop_back();
	}
	void divroot(double x0) {
		double b = a.back(), c; a.back() = 0;
		for(int i=sz(a)-1; i--;) c = a[i], a[i] = a[i+1]*x0+b, b=c;
		a.pop_back();
	}
};
