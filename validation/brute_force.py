"""Brute-force count of A202865 under the statement's reading, compared with the OEIS terms.

Reading: row sum 2 = row sum 1 + 1, row sum 3 = row sum 2 + 1, and the same for columns; entries in 0..n.
n = 1..3 enumerate all (n+1)^9 arrays; n = 4..8 use the 2 X 2 block parametrization (the rest is forced).
"""
import itertools

OEIS = [2, 42, 228, 776, 2046, 4578, 9128, 16704]


def full(n):
    c = 0
    for m in itertools.product(range(n + 1), repeat=9):
        r = [sum(m[0:3]), sum(m[3:6]), sum(m[6:9])]
        k = [m[0] + m[3] + m[6], m[1] + m[4] + m[7], m[2] + m[5] + m[8]]
        c += r[1] == r[0] + 1 and r[2] == r[1] + 1 and k[1] == k[0] + 1 and k[2] == k[1] + 1
    return c


def fast(n):
    c = 0
    R = range(n + 1)
    for s in range(3 * n + 1):
        for p, q, u, d in itertools.product(R, repeat=4):
            rest = (s - p - q, s + 1 - u - d, s - p - u, s + 1 - q - d, 1 + p + q + u + d - s)
            c += all(0 <= v <= n for v in rest)
    return c


def closed(n):
    return n * (n + 1) * (3 * n**3 + 12 * n**2 + 3 * n - 8) // 10


for n in range(1, 9):
    got = full(n) if n <= 3 else fast(n)
    print(f"n={n}: count={got} oeis={OEIS[n-1]} formula={closed(n)} {'OK' if got == OEIS[n-1] == closed(n) else 'MISMATCH'}")
