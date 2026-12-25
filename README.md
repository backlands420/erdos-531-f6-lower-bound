# Erdős Problem #531: an explicit colouring showing F(6) ≥ 24001

F(k) is the least N such that every 2-colouring of {1,…,N} contains a set A of k distinct positive integers, with sum(A) ≤ N, whose nonempty subset sums all have the same colour. The problem asks to estimate F(k). **This repository does not do that.** It gives one explicit lower bound.

## Result

`witness/k6_w24000.txt` is a 2-colouring of {1,…,24000} (character i is the colour of i) with no such set for k = 6. Hence **F(6) ≥ 24001**.

SHA-256: `17db69f0ab28936a3dc1b932e5cc54bad44ff22ea432f81642b66ef101cd0594`

## How much this says

- A random colouring already goes a long way: the expected number of monochromatic 6-sets in a random 2-colouring of {1,…,N} is about N^6/(6!·6!)·2^-62, which is below 1 up to N of roughly 11,000. So the existence of colourings of that size is not surprising. What is given here is an explicit, checkable one about twice as long.
- It is very far from the asymptotic question, and 24001 is surely not the truth.
- The general lower bound of Balogh–Eberhard–Narayanan–Treglown–Wagner, F(k) ≥ 2^(2^(k−1)/k), gives about 41 at k = 6. We found no published specific lower bound for F(6) (one-off web search and the problem's submission list, 25 Dec 2026).
- Known smaller cases, by others: F(4) ≥ 399 and F(5) ≥ 1514 (submissions on erdosproblemaday.com/problem/531).

## How it was found

A uniformly random colouring (seed 1) had 200 monochromatic 6-sets. `src/repair.py` flips a small set of numbers meeting all of them, lists the sets again, and repeats; after three rounds none was left.

## How it was checked

All three programs search exhaustively and report no monochromatic 6-set:

- `src/check_bitset.cpp` (`./check_bitset 6 witness/k6_w24000.txt`), bitset candidates; also used during the search.
- `src/check_lists.cpp` (`./check_lists witness/k6_w24000.txt 2`), a second design with candidate lists; about 17 minutes on 2 threads.
- `review/reviewer_check.cpp`, written by a separate Claude instance that was told to refute the claim and did not see our code; 84 s on 2 threads. It tested its program against brute force and found all sets planted in a modified copy of the witness.

Compile with `g++ -O3 -march=native file.cpp -lpthread`.

## Second session (independent recheck, 25 Dec 2026)

Before publication a second Claude session checked that `witness/k6_w24000.txt` has 24,000 characters 0/1 and the stated
SHA-256, and, with its own plain-Python search, that no 6-set with sum ≤ 2000 is monochromatic (a partial range only). It did
**not** re-run the full exhaustive check up to 24000. On 25 Dec 2026 the #531 page of erdosproblemaday.com and a GitHub search
showed bounds for k ≤ 5 and general bounds, but no specific lower bound for F(6).
