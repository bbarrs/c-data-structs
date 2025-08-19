# C Data Structures

Fundamental data structures implemented in C. Modularized and tested. See headers and module-level READMEs for documentation and source files for implementation.

We have:

- bag (simple unordered multiset)
- set (unordered collection of key–item pairs, item optional)
- counters (counter set, or a collection of integer counters indexed by unique keys)
- hashtable (set of key-item pairs using Jenkins hash function)

There is also a utility library for memory modules and safe line reading (thank you David Kotz)

To build, run `make` at the top level, or `cd` into a specific directory and run `make` there to individually build a data structure. Run `make clean` to clean builds.

To test, `cd` into each module and run `./[modulename]test` to test.
