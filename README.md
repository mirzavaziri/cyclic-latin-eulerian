# Cyclic Latin Eulerian numbers

Verification code and data for the paper *Cyclic Latin Eulerian Numbers* by **Madjid Mirzavaziri** and
**Daniel Yaqubi** ([arXiv:2609.28808](https://arxiv.org/abs/2609.28808)).

Archived version: [doi:10.5281/zenodo.25598431](https://doi.org/10.5281/zenodo.25598431).

For a permutation `pi` of `{0,...,n-1}`, `L_pi(i,c) = (pi_i + c) mod n` is a row-reordering of the cyclic
Latin square. The paper determines the vector of column ascents of `L_pi`, and with it all cyclic Latin
Eulerian numbers, and studies the inventory `D_n(m)`: the number of `pi` whose successive differences
modulo `n` take each value `d` exactly `m_d` times.

**Correction.** Version 1 of the paper observed, for small `n`, that the cyclic Latin Eulerian numbers look
invariant under all permutations of the index. This is false from `n = 4` on: the value at `(1,1,2,2)` is 2 and
the value at `(1,2,1,2)` is 0. The symmetry group is the dihedral group of order `2n`.

The Python script uses only the standard library; the C++ programs need a C++17 compiler.

| file | checks | typical run |
|---|---|---|
| `code/verify.py` | column-ascent vectors and the explicit formula, the symmetry group (n = 3..7), the endpoint-refined Eulerian formula, single- and two-value profiles, paths versus cycles (n <= 8) | `python3 verify.py` |
| `code/inventory.cpp` | full enumeration: support sizes `R_n`, rows `T_n^c(m)`, `D_n` on balanced profiles; writes the files in `data` | `g++ -O3 -o inventory inventory.cpp && ./inventory 12` |
| `code/balanced.cpp` | which balanced profiles are realizable (n = 3..16), sign patterns of the Williams ordering, multisets without an admissible ordering | `g++ -O3 -std=c++17 -o balanced balanced.cpp && ./balanced 9` |

Run the programs from inside the `code` folder.

| data file | content |
|---|---|
| `data/support_sizes.csv` | `R_n` for n <= 12 |
| `data/total_ascents.csv` | `T_n^c(m)` for n <= 12 and all m from n-1 to (n-1)^2 |
| `data/balanced_profiles.csv` | `D_n(m)` for all balanced profiles, 5 <= n <= 12 |

The folder `paper` contains the current version of the paper.

## License

The code and data are under the MIT license, see `LICENSE`. The files in `paper` are not covered by it; copyright remains with the authors.
