#!/usr/bin/env python3
# usage: Fibonacci.py <binary>; compares with 2x2 matrix power (big ints)
import random, subprocess, sys
random.seed(6)

def matfib(n, m):  # [[1,1],[1,0]]^n = [[F(n+1),F(n)],[F(n),F(n-1)]]
    R, A = [[1, 0], [0, 1]], [[1, 1], [1, 0]]
    mul = lambda X, Y: [[(X[0][0]*Y[0][0] + X[0][1]*Y[1][0]) % m,
                         (X[0][0]*Y[0][1] + X[0][1]*Y[1][1]) % m],
                        [(X[1][0]*Y[0][0] + X[1][1]*Y[1][0]) % m,
                         (X[1][0]*Y[0][1] + X[1][1]*Y[1][1]) % m]]
    while n:
        if n & 1: R = mul(R, A)
        A = mul(A, A); n >>= 1
    return R[0][1] % m, R[0][0] % m

cases = []
for _ in range(20000):
    n = random.choice([random.randint(0, 10 ** 18), random.randint(0, 2 ** 62),
                       2 ** 62, random.randint(0, 100)])
    m = random.choice([10 ** 9 + 7, 10 ** 18 + 9 - 18, 10 ** 18, 999999999999999989,
                       random.randint(1, 10 ** 18), 1, 2])
    cases.append((n, m))
inp = "".join("%d %d\n" % c for c in cases)
out = subprocess.run([sys.argv[1], "x"], input=inp, capture_output=True,
                     text=True, check=True).stdout.split()
bad = 0
for i, (n, m) in enumerate(cases):
    if (int(out[2 * i]), int(out[2 * i + 1])) != matfib(n, m):
        bad += 1
        if bad < 4: print("BAD", n, m)
print("matrix cases:", len(cases), "bad:", bad)
sys.exit(1 if bad else 0)
