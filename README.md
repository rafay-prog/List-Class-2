# List / myList — Array Utilities in C++

A small C++ console program that demonstrates polymorphism using an abstract
base class (`List`) and a concrete derived class (`myList`). The classes wrap
a dynamically allocated integer array and provide several array-processing
utilities: intersection, subsequence search, prime filtering, and distinct
prime extraction.

## Contents

- `bubbleSort(int* arr, int size)` — free function that sorts an array in
  ascending order using bubble sort.
- `class List` — abstract base class holding the array (`arr`), its
  allocated/maximum size (`maxSize`), and current size (`currentSize`).
  Declares (and partially defines) the interface:
  - `arrayIntersection(int* arr2, int size2)`
  - `findSubArr(int* arr2, int size2)`
  - `findPrime()`
  - `distinctPrime()`
- `class myList : public List` — concrete implementation of all four
  virtual methods.

## What each method does

| Method | Purpose |
|---|---|
| `arrayIntersection` | Sorts the internal array and returns the common elements shared with a second array, terminated by a sentinel `-1`. |
| `findSubArr` | Checks whether a given sequence of values appears as a contiguous subsequence inside the internal array, printing the result. |
| `findPrime` | Scans the internal array, identifies prime numbers (values with exactly two divisors), and prints them along with a count. |
| `distinctPrime` | Same as `findPrime`, but sorts the prime results and removes duplicates before returning them, terminated by a sentinel `-1`. |

## Build

Requires a C++ compiler (g++, clang++, or MSVC).

```bash
g++ -std=c++11 -o list_demo main.cpp
./list_demo
```

> Note: the program calls `system("pause")` at the end, which is
> Windows-specific. On Linux/macOS, remove or replace that line (e.g. with
> `std::cin.get()`) before compiling.

## Current `main()` behavior

The program builds an array `{2, 5, 3, 11, 2}`, wraps it in a `myList`
object, calls `distinctPrime()`, and prints the distinct prime numbers found.
Other demonstrations (`findPrime`, `findSubArr`, `arrayIntersection`) are
present in the code but commented out in `main()` — uncomment the relevant
blocks to try them.

## Known issues / things to be aware of

This code was written as a learning exercise and has a few bugs worth noting
before relying on it:

- **Zero-length allocations with off-by-one writes**: arrays like
  `intersectionArray`, `primeArray`, and `newArray` are allocated with size
  `0` (`new int[0]`) and then written to via `array[size - 1]` as the size
  grows. This works in practice on most compilers/heaps but is undefined
  behavior — a fixed-capacity buffer or a `std::vector` would be safer.
- **Out-of-bounds read**: loops that compare `arr[i] != arr[i + 1]` (in
  `arrayIntersection` and the dedup step of `distinctPrime`) read one past
  the last valid index on the final iteration.
- **Pure virtual functions with bodies**: `arrayIntersection` and
  `findSubArr` are declared `= 0` in `List` but still given a full
  function body. This is legal C++ (a pure virtual function may have a
  definition), but that base implementation is never actually used since
  `myList` overrides both methods with its own (duplicate) versions.
- **Memory ownership**: callers of `arrayIntersection` and `distinctPrime`
  receive a raw heap-allocated array and are responsible for `delete[]`-ing
  it; the current `main()` does not do this, leaking memory.

## Suggested improvements

- Replace raw arrays and sentinel values (`-1`) with `std::vector<int>`.
- Use `std::set` or sort-and-unique (`std::unique`) for distinct/intersection
  logic instead of manual index bookkeeping.
- Move the shared logic out of the pure virtual base methods, or remove the
  bodies entirely and keep `List` purely abstract.
- Replace `system("pause")` with a portable exit prompt.
