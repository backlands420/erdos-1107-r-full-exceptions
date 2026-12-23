#!/usr/bin/env python3
"""Independent check of the exception lists with Python big integers as bitsets (needs numpy only to list the zeros).
usage: python3 bigint_check.py r N        prints count, largest and SHA-256 of the list (one number per line)"""
import sys, hashlib, time
import numpy as np
r, N = int(sys.argv[1]), int(float(sys.argv[2])); t = time.time()
R = 1
while (R + 1) ** r <= N: R += 1
ps = [p for p in range(2, R + 1) if all(p % q for q in range(2, int(p**.5) + 1))]
A = [1]
for p in ps:
    new = []
    for a in A:
        q = p ** r
        while a * q <= N: new.append(a * q); q *= p
    A += new
A = sorted(A); assert len(set(A)) == len(A)
mask = (1 << (N + 1)) - 1
S = 1
for j in range(r + 1):
    T = S
    for a in A: T |= S << a
    S = T & mask; del T
b = np.frombuffer(S.to_bytes(N // 8 + 1, "little"), dtype=np.uint8); del S, mask
h = hashlib.sha256(); cnt = 0; last = 0; dig = [0] * 12; step = 1 << 22
for i in range(0, len(b), step):
    z = np.flatnonzero(np.unpackbits(b[i:i+step], bitorder="little") == 0) + 8 * i
    z = z[z <= N]
    if len(z):
        cnt += len(z); last = int(z[-1]); h.update(("\n".join(map(str, z.tolist())) + "\n").encode())
        for d in range(1, 12): dig[d] += int(((z >= 10**(d-1)) & (z < 10**d)).sum())
print(f"r={r} N={N} |A|={len(A)} exceptions={cnt} largest={last} sha256={h.hexdigest()} digits={dig[1:]} secs={time.time()-t:.0f}", flush=True)
