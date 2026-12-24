*This project has been created as part of the 42 curriculum by ilaakoub.*

# push_swap

## Description

`push_swap` sorts a list of unique integers using two stacks, `a` and `b`. Stack `a` starts with the input numbers, and stack `b` starts empty. The program prints the operations needed to sort `a` in ascending order, with the smallest number at the top.

The available operations are `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`. Each operation is printed on its own line.

## Build and test

Build with strict compiler warnings enabled:

```sh
make
```

Run the included smoke tests using `checker_linux`:

```sh
make test
```

`make clean` removes object files. `make fclean` also removes the `push_swap` executable. `make re` performs a clean rebuild.

## Run the program

The adaptive strategy is the default:

```sh
./push_swap 4 67 3 87 23
```

Select one strategy by placing its flag before the numbers:

```sh
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23
```

`--small` selects the fixed small-input routines and accepts inputs of up to five numbers. Inputs of five or fewer numbers use the small routines automatically, regardless of the selected strategy.

Add `--bench` before the numbers to print disorder, the actual strategy and complexity label, total operations, and per-operation counts to standard error. The operation stream remains on standard output:

```sh
ARG="4 67 3 87 23"
./push_swap --bench --complex $ARG 2> bench.txt | ./checker_linux $ARG
```

With no numbers, the program prints nothing. Invalid input, duplicate numbers, empty arguments, and integers outside the `int` range print one `Error` line to standard error.

## Algorithms

The program measures disorder before sorting. Disorder is the number of out-of-order pairs divided by the total number of pairs. A value of `0` means the input is already sorted; a value near `1` means it is highly disordered.

- **Simple (`--simple`):** Finds the smallest value, moves it to the top of `a`, and pushes it to `b`. It repeats this until the remaining values are sorted, then moves the values back to `a`. It is a baseline strategy with O(n²) worst-case operations.
- **Medium (`--medium`):** Divides rank values into chunks of about √n, pushes each chunk from `a` to `b`, then brings values back by repeatedly finding the largest rank. The full current implementation is O(n²) in the worst case because of repeated searches and rotations.
- **Complex (`--complex`):** Applies binary radix sorting to assigned ranks. It processes one bit at a time, moving zero-bit values to `b` and rotating one-bit values in `a`, then returns the values to `a`. It uses O(n log n) operations.
- **Small (`--small` or automatic for up to five numbers):** Uses fixed sorting routines for small inputs.
- **Adaptive (default):** Uses disorder to select a strategy. Below `0.2` it uses Simple; from `0.2` to below `0.5` it uses Medium; at `0.5` or above it uses Complex.

The project subject specifies O(n√n) operations for the Medium strategy. The current implementation remains O(n²), as described above; the algorithm has not been changed in this update.

## Performance targets

The subject's minimum operation-count targets are fewer than 2,000 operations for 100 numbers and fewer than 12,000 for 500 numbers. Good performance is below 1,500 and 8,000 operations; excellent performance is below 700 and 5,500, respectively. These are evaluation targets, not guaranteed results for every random input.

## Project structure

- `operations/` — stack operations.
- `libft/` — string and number helpers.
- `parsing/` — input parsing and validation.
- `sorting/` — sorting strategies.
- `utils/` — stack and parsing helpers.

## Resources

- The 42 `push_swap` subject supplied with this project.
- [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)

AI assistance was used to review the subject, organize project files, update the Makefile, and draft this README. It was not used to change the sorting algorithms' logic.
