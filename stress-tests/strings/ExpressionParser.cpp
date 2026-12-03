#include "../utilities/template.h"

#include "../../content/strings/ExpressionParser.h"

// Random cases: python3 ExpressionParser.py N seed > cases.txt
// then ./a.out cases.txt (expected values from Python's ast).
ll ev(string s) { Expr e{s}; ll v = e.expr(); assert(e.peek() == 0); return v; }

int main(int argc, char** argv) {
	vector<pair<string, ll>> hand = {
		{"-(-3)", 3}, {"2*-3", -6}, {"1-2-3", -4}, {"2^3^2", 512},
		{"-2^2", -4}, {"(-2)^2", 4}, {"2^-1", 1}, {"0^0", 1},
		{"7/2", 3}, {"-7/2", -3}, {"7/-2", -3}, {"-7%3", -1},
		{"7%-3", 1}, {"100/10/5", 2}, {"100%7%3", 2}, {"2*3%4", 2},
		{" 1 + 2 * 3 ", 7}, {"(1+2)*3", 9}, {"--5", 5}, {"+-+5", -5},
		{"2^62", 1LL << 62}, {"(-2)^63", LLONG_MIN}, {"3^39", 4052555153018976267LL},
		{"(-1)^1000000000000000000", 1}, {"(-1)^999999999999999999", -1},
		{"1^999999999999999999", 1}, {"9223372036854775807", LLONG_MAX},
		{"0", 0}, {"((((7))))", 7}, {"2*-(3+4) - 7/2", -17},
		{"1 -\t-1", 2}, {"2^3*2", 16}, {"2*3^2", 18}, {"-3^2*2", -18},
	};
	for (auto [s, v] : hand) {
		ll r = ev(s);
		if (r != v) { cerr << s << " -> " << r << " expected " << v << endl; abort(); }
	}
	int cnt = 0;
	if (argc > 1) {
		ifstream in(argv[1]);
		string line;
		while (getline(in, line)) {
			auto p = line.find('\t');
			string s = line.substr(0, p);
			ll v = stoll(line.substr(p + 1));
			ll r = ev(s);
			if (r != v) { cerr << s << " -> " << r << " expected " << v << endl; abort(); }
			cnt++;
		}
	}
	// timing: flat 1e6-char expression
	mt19937 rng(3);
	string s;
	while (sz(s) < 1000000) {
		s += to_string(rng() % 1000);
		const char* ops[] = {"+", " - ", "*2/3+", "%99-", "^2-", "*(3-2^2)+"};
		s += ops[rng() % 6];
	}
	s += "1";
	auto t0 = chrono::steady_clock::now();
	ll r = ev(s);
	double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	cout << "flat 1e6 chars: " << ms << " ms (" << r << ")" << endl;
	// deep nesting
	int D = argc > 2 ? atoi(argv[2]) : 50000;
	string d = string(D, '(') + "1" + string(D, ')');
	t0 = chrono::steady_clock::now();
	assert(ev(d) == 1);
	string u(D, '-'); u += "1";
	assert(ev(u) == (D % 2 ? -1 : 1));
	ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
	cout << "depth " << D << ": " << ms << " ms" << endl;
	cout << sz(hand) << " hand + " << cnt << " random cases. Tests passed!" << endl;
}
