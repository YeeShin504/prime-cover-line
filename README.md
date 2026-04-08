# Prime Cover Line Solver

This project computes the minimal number of straight lines required to cover all points of the form $(k, p_k)$ for $k = 1..n$, where $p_k$ is the number of primes less than or equal to $k$, as described in [OEIS A373813](https://oeis.org/A373813).

## Problem Statement

Given the set of points $\{(k, p_k) \mid 1 \leq k \leq n\}$, find the smallest number $a(n)$ of straight lines needed to cover all these points.

- A point $(x,y)$ is covered by a line if it lies on that line.
- The lines can have any slope and intercept, but must be straight.
- The sequence $a(n)$ is listed in [OEIS A373813](https://oeis.org/A373813).

## Example

For $n=3$, the points are $(1,2), (2,3), (3,5)$. The minimal number of lines to cover these is $2$:

- Line 1: through $(1,2)$ and $(2,3)$ (slope $1$)
- Line 2: through $(2,3)$ and $(3,5)$ (slope $2$)

## Usage

### Build

This project uses CMake. To build:

```sh
mkdir -p build
cd build
cmake ..
make
```

### Run

From the `build` directory, run the solver:

```sh
./solver -s <I> -n <N> --output <output.jsonl>
```

- `-s <I>`: Starting index (default: 0, zero-based)
- `-n <N>`: Number of points (uses the first $N$ primes)
- `--output <output.jsonl>`: Output file in JSONL format

Example:

```sh
./solver -n 10 --output test.jsonl
```

### Output

The output is a JSONL file containing the minimal number of lines and a list of lines used to cover the points. This list may not be unique, but it will always contain the minimal number of lines.

```jsonl
{"row_number": 1, "prime_number": 2, "number_of_lines": 1, "lines": [[2]]}
{"row_number": 2, "prime_number": 3, "number_of_lines": 1, "lines": [[2, 3]]}
{"row_number": 3, "prime_number": 5, "number_of_lines": 2, "lines": [[2, 5], [2, 3]]}
```

The fields are:
- `row_number`: The index $k$ of the point $(k, p_k)$.
- `prime_number`: The $k$-th prime number $p_k$.
- `number_of_lines`: The minimal number of lines required to cover the first $k$ points.
- `lines`: A list of lines, where each line is represented by the list of `prime_number` values it covers.


## References

- [OEIS A373813](https://oeis.org/A373813): Minimal number of lines to cover $(k, \text{prime}(k))$
- [Awkward Primes - Numberphile (YouTube)](https://www.youtube.com/watch?v=VFoIPlUalRY)
- [Sage program for lines covering points](https://github.com/maxale/oeis/blob/main/a3738xx_lines_covering_points.sage)

## License

MIT License
