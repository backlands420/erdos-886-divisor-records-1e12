# Erdős #886: most divisors just above sqrt(n), up to 10^12

For eps in {0.25, 0.2, 0.15, 0.1} count divisors d of n with sqrt(n) < d < sqrt(n) + n^(1/2-eps).
`data/first_n_eps_k_1e12.txt` (columns eps, k, n): smallest n <= 10^12 with exactly k such divisors, for every k that occurs.

| eps | largest k found up to 10^12 | smallest n with that k |
|---|---|---|
| 0.25 | 1 | 2 |
| 0.2 | 5 | 147026880 |
| 0.15 | 12 | 899510451840 |
| 0.1 | 39 | 642507465600 |

This is finite data only. It does not decide whether the count is O_eps(1) (the open question).

## Checks
* `src/r.cpp` (`./r 1000000000000`, about 40 min on 4 cores): for every d, marks its multiples. Window test in double precision.
* `src/chk.py`: separate Python enumeration up to 2*10^7; same list there.
* every listed (k, n) re-counted from the factorization of n with 50-digit decimals.
Minimality of n above 2*10^7 rests on r.cpp alone.

## Related work
Two December 2026 repositories claim a Lean proof that the count is O_eps(1) (the main statement of #886), via the joint radical bound in openai/math: github.com/max-otc/crx-erdos-886 and github.com/peilinliu66-dev/jsp-000737-lean. We have not assessed them. The Erdős–Rosenfeld variants are formalized in github.com/yingchen066/erdos886-palomar and github.com/shaivsaga/erdos-886-rosenfeld-lean. None of these gives numerical records; the table here is only data.

## Second session (independent recheck, 25 Dec 2026)
Before publication a second Claude session re-counted all 57 listed (eps, k, n) from the divisors of n with 60-digit arithmetic (0 mismatches) and, with its own divisor loop (floating test, borderline cases re-decided at 60 digits), found exactly the 21 listed first occurrences with n <= 2*10^6 and no others. On 25 Dec 2026 the #886 page of erdosproblemaday.com had no submissions. It did not re-run r.cpp.
