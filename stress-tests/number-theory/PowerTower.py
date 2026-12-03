#!/usr/bin/env python3
# usage: PowerTower.py <binary>; compares against exact big ints
# (small towers) and against a period-detection brute (long towers).
import random, subprocess, sys
random.seed(4)
LIMBITS = 1 << 21

def exact(a):  # exact value of a tower, or None if too big
    v = 1
    for x in reversed(a):
        if x >= 2 and v * x.bit_length() > LIMBITS:
            return None
        v = x ** v
    return v

def exact_mod(a, m):  # top power via Python pow with exact exponent
    if not a:
        return 1 % m
    e = exact(a[1:])
    if e is None:
        return None
    return pow(a[0], e, m)

CAP = 10 ** 7
def capped(a, i):
    if i == len(a):
        return 1
    x, e = a[i], capped(a, i + 1)
    if x == 1 or e == 0:
        return 1
    if x == 0:
        return 0
    if e >= 64:
        return CAP
    return min(x ** e, CAP)

def period_mod(a, i, m):  # tail/period of a^k mod m, no phi used
    if i == len(a):
        return 1 % m
    x = a[i] % m
    seen, seq, k, cur = {}, [], 0, 1 % m
    while cur not in seen:
        seen[cur] = k; seq.append(cur); cur = cur * x % m; k += 1
    t = seen[cur]; p = k - t
    e = capped(a, i + 1)
    if e < CAP and e < t:
        return seq[e]
    em = period_mod(a, i + 1, p)  # e mod p
    return seq[t + (em - t) % p]

def gen_small():
    k = random.randint(0, 5)
    pool = random.choice([[0, 1], [0, 1, 2], [0, 1, 2, 3, 4], list(range(0, 12)),
                          [2, 3], [0, 2, 4, 6, 8, 12, 16]])
    a = [random.choice(pool) for _ in range(k)]
    m = random.choice([1, 2, 3, 4, 6, 8, 12, 16, 24, 36, 48, 64, 100, 128, 1000,
                       1024, 720720, random.randint(1, 100),
                       random.randint(1, 10 ** 9), 2 ** 30, 2 ** 31,
                       10 ** 9, 999999937])
    if a and random.random() < 0.2:
        a[0] = m * random.randint(1, 5)  # base multiple of m
    if random.random() < 0.1:
        a = [random.randint(0, 10 ** 18) for _ in range(random.randint(1, 2))]
    return a, m

def run(binary, cases):
    inp = "".join("%d %d %s\n" % (len(a), m, " ".join(map(str, a))) for a, m in cases)
    out = subprocess.run([binary], input=inp, capture_output=True, text=True, check=True).stdout.split()
    return list(map(int, out))

binary = sys.argv[1]
cases, want = [], []
while len(cases) < 60000:
    a, m = gen_small()
    r = exact_mod(a, m)
    if r is None:
        continue
    cases.append((a, m)); want.append(r)
got = run(binary, cases)
bad = [(c, w, g) for c, w, g in zip(cases, want, got) if w != g]
print("exact cases:", len(cases), "bad:", len(bad), bad[:3])

cases, want = [], []
for _ in range(3000):
    k = random.randint(1, 40)
    a = [random.choice([0, 1, 2, 3, 6, random.randint(0, 50), random.randint(0, 10 ** 9)])
         for _ in range(k)]
    m = random.choice([random.randint(1, 3000), 2 ** random.randint(0, 11), 2048, 1728])
    cases.append((a, m)); want.append(period_mod(a, 0, m))
got = run(binary, cases)
bad2 = [(c, w, g) for c, w, g in zip(cases, want, got) if w != g]
print("period cases:", len(cases), "bad:", len(bad2), bad2[:3])
sys.exit(1 if bad or bad2 else 0)
