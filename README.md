# Erdős #1110 — exact A401291 table to n = 10^7

Author: David Balsa <davidbp87@gmail.com> (consent to publish: yes).
AI disclosure: Muse (Meta), model Muse Spark 1.3, did the literature
check, code, computation and write-up under David's standing commission;
David authorised the work and did not personally check the mathematics.
No peer review. This is a finite partial result (exact data), not a
solution of Erdős #1110 and not prize-eligible (#1110 carries no prize
in the teorth database, checked 2026-12-29).

## Statement and scope

Erdős #1110 (Erdős–Lewin) concerns representability of integers as sums
of distinct coprime-base powers p^i q^j, no one dividing another. The
general density / infinitely-many-coprime-nonrepresentable questions
have 2026 claims by others (Yu–Chen, Kamegai, Cresswell's Lean
development; EPAD review yadsvh, 2026-12-27) — not duplicated here.

This package computes the associated finite function (OEIS A401291)

  a(n) = maximum possible smallest part in a partition of n into
         3-smooth parts 2^a 3^b, no part dividing another,

exactly for every n <= 10^7. Known before: OEIS b-file b401291.txt to
n = 10,000 (downloaded and read in full, including its Links section:
no link to a longer table; rechecked 2026-12-29) and EPAD submission
dz8twe (VERIFIED 2026-12-26) extending the table to n = 100,000, with
a(10000) = 1296, a(50000) = 3456, a(100000) = 6912 — declared known,
not claimed as new. Novelty check 2026-12-29 before computing and
again before publishing: EPAD submissions on #1110 (dz8twe table to
10^5; yadsvh general statements), OEIS A401291 b-file/Links (to 10^4),
Zenodo API query "A401291" (0 records) and "erdos 1110" (0 records),
DataCite API query A401291 (total 0), teorth database row #1110
(open, no prize, OEIS A401291), GitHub code search A401291 (no table
beyond OEIS range found). This is a negative search result, not a
priority proof.

## Result

Exact a(n) for all n = 1..10^7 (9,900,000 values beyond the EPAD
10^5 frontier). Checkpoints: a(200000) = 13824, a(500000) = 41472,
a(1000000) = 82944, a(10000000) = 839808;
sum_{n<=10^7} a(n) = 3199062300108. Window minima of a(n) over each
block (k*10^6, (k+1)*10^6] are in data/window-minima.txt (e.g. min
279936 on (9*10^6, 10^7], first at n = 9006379); a(n) every 100,000 in
data/checkpoints.txt. The full table data/a401291.txt (141 MB) is not
stored; census.cpp regenerates it byte-for-byte, SHA-256
b9ea5ed736cf604c4e2c628a0060f178258e1cf5ede2ae7c355646757cb6b2d1
(see results.txt).

## Method

An antichain of parts 2^a 3^b has a strictly increasing exactly when
b is strictly decreasing. Key equivalence: a(n) >= m iff n is a sum of
antichain parts each >= m (the smallest part of an optimal partition
is >= m; conversely any such sum has smallest part >= m). For each
3-smooth m in decreasing order, census.cpp runs a bitset DP over the
2-exponent columns a: dp[b] = attainable sums using processed columns
whose last chosen part has 3-exponent b (sentinel b = BMAX+1: nothing
chosen); adding part 2^a 3^b (>= m) shifts the union of dp[b'], b' > b,
by the part. The first (largest) m reaching n is a(n). Each m prints a
checkpoint line (newly assigned / remaining); the run is exact integer
bitset arithmetic, no floating point.

## Verification (adversarial)

- verify2.cpp: independent transposed DP (columns = 3-exponent b,
  2-exponent strictly decreasing), recomputes a(n) to n = 10^6 and
  compares every value with the table: 0 mismatches,
  sum = 38941357283.
- verify.py (stdlib only): brute-force a(n) from the definition
  (explicit antichain enumeration) for n <= 300, OEIS/EPAD checkpoints
  a(9996..10000), a(50000), a(100000), 3-smoothness of every a(n),
  a(s) = s for 3-smooth s, negative controls.
- Prefix n <= 10,000 matches the OEIS b-file exactly (diff, 0 lines).
- Clean-copy run of run.sh (see below) passes.

## Reproduce

  ./run.sh          # census to 10^6, verify2 to 10^6, verify.py
  FULL=1 ./run.sh   # census to 10^7 (~32 s, nice -n 10), SHA-256 check

## Limitations

Finite data only. It does not prove any density statement, the
growth rate of a(n), or anything about pairs {p,q} != {2,3}. The
general #1110 questions are untouched by this computation.
