# Brute-force checks for content/number-theory/NTFacts.txt. Prints OK.
# Compiles NTFacts_primes.cpp (sieve to 1e9 + PrimeCounting.h), ~30 s.
import os, subprocess, random, itertools
from math import gcd, comb, isqrt, prod
R = random.Random(7)
HERE = os.path.dirname(os.path.abspath(__file__))

def factor(n):
    f = {}; d = 2
    while d * d <= n:
        while n % d == 0: f[d] = f.get(d, 0) + 1; n //= d
        d += 1
    if n > 1: f[n] = f.get(n, 0) + 1
    return f
def divisors(n): return [d for d in range(1, n + 1) if n % d == 0]
def phi(n): return sum(1 for i in range(1, n + 1) if gcd(i, n) == 1)
def isprime(n): return n > 1 and all(n % d for d in range(2, isqrt(n) + 1))
def lcm(a, b): return a // gcd(a, b) * b
def vp(n, p):
    if n == 0: return 10 ** 9
    c = 0
    while n % p == 0: n //= p; c += 1
    return c
def digsum(n, p):
    s = 0
    while n: s += n % p; n //= p
    return s

# divisor functions
for n in range(1, 2000):
    f = factor(n); ds = divisors(n)
    assert len(ds) == prod(e + 1 for e in f.values())
    assert sum(ds) == prod((p ** (e + 1) - 1) // (p - 1) for p, e in f.items())
for n in range(1, 500):
    assert sum(len(divisors(i)) for i in range(1, n + 1)) == sum(n // i for i in range(1, n + 1))

# Legendre, Kummer, Wilson, LTE
fact = [1]
for i in range(1, 400): fact.append(fact[-1] * i)
for p in [2, 3, 5, 7, 11]:
    for n in range(0, 300):
        leg = 0; q = p
        while q <= n: leg += n // q; q *= p
        assert vp(fact[n], p) == leg == (n - digsum(n, p)) // (p - 1)
        for k in range(0, n + 1):
            a, b, carry, carries = k, n - k, 0, 0
            while a or b or carry:
                s = a % p + b % p + carry; carry = s >= p; carries += carry
                a //= p; b //= p
            assert vp(comb(n, k), p) == carries
for n in range(0, 200):
    for k in range(0, n + 1): assert (comb(n, k) % 2 == 1) == (k & n == k)
for n in range(2, 400):
    w = fact[n - 1] % n
    assert (w == n - 1) == isprime(n)
    if n > 4 and not isprime(n): assert w == 0
for p in [3, 5, 7, 11, 13]:
    for a in range(1, 60):
        for b in range(1, 60):
            if (a - b) % p or a % p == 0 or a == b: continue
            for n in range(1, 12):
                assert vp(a ** n - b ** n, p) == vp(a - b, p) + vp(n, p)
for a in range(1, 80, 2):
    for b in range(1, 80, 2):
        if a == b: continue
        for n in range(2, 14, 2):
            assert vp(abs(a ** n - b ** n), 2) == vp(abs(a - b), 2) + vp(a + b, 2) + vp(n, 2) - 1

# gcd / lcm sums
PH = [0] + [phi(i) for i in range(1, 400)]
for n in range(1, 300):
    ds = divisors(n)
    assert sum(gcd(i, n) for i in range(1, n + 1)) == sum(d * PH[n // d] for d in ds)
    assert 2 * sum(lcm(i, n) for i in range(1, n + 1)) == n * (1 + sum(d * PH[d] for d in ds))
for n in range(1, 120):
    assert sum(gcd(i, j) for i in range(1, n + 1) for j in range(1, n + 1)) == sum(PH[d] * (n // d) ** 2 for d in range(1, n + 1))
    assert sum(gcd(i, j) == 1 for i in range(1, n + 1) for j in range(1, n + 1)) == 2 * sum(PH[1:n + 1]) - 1
for a in range(2, 7):
    for m in range(1, 20):
        for n in range(1, 20): assert gcd(a ** m - 1, a ** n - 1) == a ** gcd(m, n) - 1

# linear congruence
for m in range(1, 60):
    for a in range(0, m):
        for b in range(0, m):
            sols = [x for x in range(m) if (a * x - b) % m == 0]
            g = gcd(a, m)
            if b % g: assert not sols; continue
            mg = m // g
            x0 = (b // g) * pow(a // g, -1, mg) % mg if mg > 1 else 0
            assert sols == [x0 + k * mg for k in range(g)]
# x^2 = 1 mod n
for n in range(2, 3000):
    c = sum(1 for x in range(n) if x * x % n == 1)
    f = factor(n); k = sum(1 for p in f if p != 2); a = f.get(2, 0)
    assert c == 2 ** k * (1 if a <= 1 else 2 if a == 2 else 4)
# huge exponents
for m in range(1, 300):
    ph = PH[m]; L = m.bit_length()
    for a in range(0, m):
        for k in range(L, L + 3 * ph + 3):
            assert pow(a, k, m) == pow(a, ph + k % ph, m)
# Euler criterion, QR facts
for p in [q for q in range(3, 600) if isprime(q)]:
    sq = {x * x % p for x in range(1, p)}
    assert len(sq) == (p - 1) // 2
    for a in range(1, p): assert (pow(a, (p - 1) // 2, p) == 1) == (a in sq)
    assert ((p - 1) in sq) == (p % 4 == 1)
    assert (2 in sq) == (p % 8 in (1, 7))
# Frobenius / Sylvester
for a in range(1, 30):
    for b in range(1, 30):
        if gcd(a, b) != 1: continue
        rep_ = set(x * a + y * b for x in range(b + 1) for y in range(a + 1))
        non = [n for n in range(0, a * b) if n not in rep_]
        assert len(non) == (a - 1) * (b - 1) // 2
        assert (max(non) if non else -1) == a * b - a - b
# sums of squares
for n in range(1, 1500):
    f = factor(n)
    r2 = sum(1 for x in range(-isqrt(n), isqrt(n) + 1) for y in [isqrt(n - x * x)] if y * y == n - x * x for s in ([1] if y == 0 else [1, 1]))
    assert r2 == 4 * (sum(1 for d in divisors(n) if d % 4 == 1) - sum(1 for d in divisors(n) if d % 4 == 3))
    assert (r2 > 0) == all(e % 2 == 0 for p, e in f.items() if p % 4 == 3)
    three = any(isqrt(n - x * x - y * y) ** 2 == n - x * x - y * y for x in range(isqrt(n) + 1) for y in range(isqrt(n - x * x) + 1))
    m = n
    while m % 4 == 0: m //= 4
    assert three == (m % 8 != 7)
four_ok = set(a * a + b * b + c * c + d * d for a in range(40) for b in range(a, 40) for c in range(b, 40) for d in range(c, 40))
assert all(n in four_ok for n in range(0, 1500))

# highly composite: max d(n), n <= 10^k (search over n = prod p_i^e_i
# with e non-increasing on the first primes: provably contains a max)
P = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53]
def maxd(N):
    best = (1, 1)
    def go(i, n, d, emax):
        nonlocal best
        if (d, -n) > (best[0], -best[1]): best = (d, n)
        p = P[i]; e = 0; m = n
        while e < emax and m * p <= N:
            m *= p; e += 1; go(i + 1, m, d * (e + 1), e)
    go(0, 1, 1, 64)
    return best
want = {3: (32, 840), 6: (240, 720720), 9: (1344, 735134400),
        12: (6720, 963761198400), 15: (26880, 866421317361600),
        18: (103680, 897612484786617600)}
for k, v in want.items(): assert maxd(10 ** k) == v, (k, maxd(10 ** k))
# brute cross-check small range with a divisor sieve
N = 10 ** 6; dc = [0] * (N + 1)
for i in range(1, N + 1):
    for j in range(i, N + 1, i): dc[j] += 1
for k in range(1, 7):
    m = max(dc[1:10 ** k + 1]); assert maxd(10 ** k)[0] == m

# Gray code
for i in range(1 << 12):
    g = i ^ (i >> 1); x = g; s = 1
    while s < 64: x ^= x >> s; s <<= 1
    assert x == i
    gn = (i + 1) ^ ((i + 1) >> 1)
    assert bin(g ^ gn).count("1") == 1 and g ^ gn == ((i + 1) & -(i + 1))

# Fibonacci
F = [0, 1]
for i in range(400): F.append(F[-1] + F[-2])
for m in range(1, 60):
    for n in range(1, 60):
        assert F[m + n] == F[m] * F[n + 1] + F[m - 1] * F[n]
        assert gcd(F[m], F[n]) == F[gcd(m, n)]
        if n % m == 0: assert F[n] % F[m] == 0
        if m >= 3 and F[n] % F[m] == 0: assert n % m == 0
for k in range(0, 150):
    assert F[2 * k] == F[k] * (2 * F[k + 1] - F[k])
    assert F[2 * k + 1] == F[k] ** 2 + F[k + 1] ** 2
for n in range(1, 150):
    assert F[n - 1] * F[n + 1] - F[n] ** 2 == (-1) ** n
    assert sum(F[1:n + 1]) == F[n + 2] - 1
    assert sum(x * x for x in F[1:n + 1]) == F[n] * F[n + 1]
    assert sum(comb(n - k, k) for k in range(n // 2 + 1)) == F[n + 1]
# Zeckendorf: greedy gives non-consecutive, and representation is unique
cnt = {}
fibs = F[2:20]
for mask in range(1 << len(fibs)):
    if mask & (mask >> 1): continue
    s = sum(fibs[i] for i in range(len(fibs)) if mask >> i & 1)
    cnt[s] = cnt.get(s, 0) + 1
for n in range(1, F[20]): assert cnt.get(n) == 1
def pisano(m):
    if m == 1: return 1
    a, b, i = 0, 1, 0
    while True:
        a, b = b, (a + b) % m; i += 1
        if a == 0 and b == 1: return i
PI = {m: pisano(m) for m in range(1, 2001)}
for m in range(1, 2001): assert PI[m] <= 6 * m
for m in range(1, 200):
    for n in range(1, 200): assert pisano(lcm(m, n)) == lcm(PI[m], PI[n])
for p in range(7, 2001):
    if isprime(p):
        if p % 10 in (1, 9): assert (p - 1) % PI[p] == 0
        if p % 10 in (3, 7): assert 2 * (p + 1) % PI[p] == 0
assert PI[2] == 3 and PI[5] == 20 and PI[10] == 60
for k in range(3, 6): assert pisano(10 ** k) == 15 * 10 ** (k - 1)

# binomials
for n in range(0, 40):
    for m in range(0, 40):
        for r in range(0, 30):
            assert sum(comb(m, k) * comb(n, r - k) for k in range(r + 1)) == comb(m + n, r)
    for r in range(0, n + 1):
        assert sum(comb(i, r) for i in range(r, n + 1)) == comb(n + 1, r + 1)
        assert sum(comb(r + k, k) for k in range(n + 1)) == comb(r + n + 1, n)
        assert sum((-1) ** k * comb(n, k) for k in range(r + 1)) == (-1) ** r * (comb(n - 1, r) if n >= 1 else 1)
    assert sum(k * comb(n, k) for k in range(n + 1)) * 2 == n * 2 ** n
    assert sum(k * k * comb(n, k) for k in range(n + 1)) * 4 == n * (n + 1) * 2 ** n
    assert sum(comb(n, k) ** 2 for k in range(n + 1)) == comb(2 * n, n)
    assert sum((-1) ** k * comb(n, k) for k in range(n + 1)) == (n == 0)
    if n >= 1: assert sum(comb(n, 2 * k) for k in range(n // 2 + 1)) == 2 ** (n - 1)
    for k in range(0, n + 1):
        for m in range(k, n + 1): assert comb(n, m) * comb(m, k) == comb(n, k) * comb(n - k, m - k)

# sums of powers
from fractions import Fraction
for n in range(0, 200):
    assert sum(i ** 5 for i in range(1, n + 1)) * 12 == n * n * (n + 1) ** 2 * (2 * n * n + 2 * n - 1)
    assert sum((2 * i - 1) ** 2 for i in range(1, n + 1)) * 3 == n * (2 * n - 1) * (2 * n + 1)
    assert sum(i * (i + 1) for i in range(1, n + 1)) * 3 == n * (n + 1) * (n + 2)
    for x in [Fraction(-3), Fraction(2), Fraction(1, 3), Fraction(5)]:
        assert sum(i * x ** i for i in range(n)) == (x - n * x ** n + (n - 1) * x ** (n + 1)) / (1 - x) ** 2

# primes: pi(x) and max gaps (C++ helper)
exe = "/tmp/ntfacts_primes"
subprocess.run(["g++", "-O2", "-std=c++17", "-o", exe, os.path.join(HERE, "NTFacts_primes.cpp")], check=True)
out = subprocess.run([exe], capture_output=True, text=True, check=True).stdout.split("\n")
sieve = {}; lucy = {}
for line in out:
    t = line.split()
    if not t: continue
    if t[0] == "sieve": sieve[int(t[1])] = tuple(map(int, t[2:]))
    else: lucy[int(t[1])] = int(t[2])
pis = {10 ** 3: 168, 10 ** 4: 1229, 10 ** 5: 9592, 10 ** 6: 78498, 10 ** 7: 664579,
       10 ** 8: 5761455, 10 ** 9: 50847534, 10 ** 10: 455052511,
       10 ** 11: 4118054813, 10 ** 12: 37607912018}
for x, v in pis.items():
    assert lucy[x] == v
    if x in sieve: assert sieve[x][0] == v
gaps = {10 ** 6: (114, 492113), 10 ** 7: (154, 4652353), 10 ** 8: (220, 47326693),
        10 ** 9: (282, 436273009)}
for x, (g, at) in gaps.items(): assert sieve[x][1:] == (g, at), (x, sieve[x])
# the gap 1442 below 1e18 exists (maximality is from the published table)
def mr(n):
    if n < 2: return False
    for p in [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]:
        if n % p == 0: return n == p
    d, s = n - 1, 0
    while d % 2 == 0: d //= 2; s += 1
    for a in [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]:
        x = pow(a, d, n)
        if x in (1, n - 1): continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1: break
        else: return False
    return True
q = 804212830686677669
assert mr(q) and mr(q + 1442) and not any(mr(q + i) for i in range(1, 1442))
print("OK")
