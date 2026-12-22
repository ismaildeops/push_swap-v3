*This project has been created as part of the 42 curriculum by ilaakoub.*

# push_swap

## Description

`push_swap` sorts a list of unique integers using two stacks, `a` and `b`. Stack `a` starts with the input numbers, and stack `b` starts empty. The program prints the operations needed to sort `a` in ascending order, with the smallest number at the top.

The available operations are `sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, and `rrr`. Each operation is printed on its own line.

## Instructions

Build the program from the project root:

```
make
```

Run the adaptive strategy, which is the default:

```
./push_swap 4 67 3 87 23
```

Choose a strategy with an optional flag:

```
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23
```

`--small` is also available for inputs containing two to five numbers. Non-numeric or duplicate arguments produce `Error` on standard error.

To check a result with the included Linux checker, make the checker executable once, then run:

```
chmod +x checker_linux
ARG="4 67 3 87 23"
./push_swap --complex $ARG | ./checker_linux $ARG
```

`make clean` removes object files. `make fclean` also removes the `push_swap` executable.

## Algorithms

The program measures disorder before sorting. Disorder is the number of out-of-order pairs divided by the total number of pairs. A value of `0` means the input is already sorted; a value near `1` means it is highly disordered.

- **Simple (`--simple`):** Finds the smallest value, moves it to the top of `a`, and pushes it to `b`. It repeats this until the remaining values are sorted, then moves the values back to `a`. This selection-style method is a clear baseline and uses O(n²) Push_swap operations in the worst case.

- **Medium (`--medium`):** Divides rank values into chunks of about √n, pushes each chunk from `a` to `b`, then brings values back by repeatedly finding the largest rank. Chunking organizes the first pass, but the repeated search and rotations make the complete implementation O(n²) in the worst case.

- **Complex (`--complex`):** Applies binary radix sorting to the assigned ranks. It processes one bit at a time, moving zero-bit values to `b` and rotating one-bit values in `a`, then returns the values to `a`. It uses O(n log n) Push_swap operations.

- **Small (`--small`):** Uses fixed sorting routines for inputs of two to five values.

- **Adaptive (default):** Uses the measured disorder to select a strategy. Below `0.2` it uses Simple; from `0.2` to below `0.5` it uses Medium; at `0.5` or above it uses Complex. These thresholds follow the subject's low-, medium-, and high-disorder ranges.

## Complexity and subject notes

The complexity classes above count emitted Push_swap operations, as required by the subject. The disorder calculation itself scans all pairs, taking O(n²) comparisons and O(1) extra space. The stack nodes and parsed input use O(n) memory; the sorting routines use O(1) additional working memory beyond that storage.

The subject's target for the Medium strategy is O(n√n) operations. The current implementation's chunk-distribution pass is O(n√n), but its repeated maximum search and repositioning make the full strategy O(n²). The subject also describes an optional `--bench` mode. This project does not implement `--bench`. The parser checks numeric form and duplicates, but does not reliably reject values outside the `int` range.

The subject's minimum operation-count targets are fewer than 2,000 operations for 100 numbers and fewer than 12,000 for 500 numbers. These are evaluation targets, not results claimed by this README.

## Project structure

- `operations/` — stack operations

- `libft/` — string and number helpers

- `parsing/` — input parsing and validation

- `sorting/` — sorting strategies

- `utils/` — stack and parsing helpers

## Resources

- The 42 `push_swap` subject supplied with this project.

- [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))

- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)

- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)

AI assistance was used to review the subject, organize project files, update the Makefile, and draft this README. It was not used to change the sorting algorithms' logic.

Still
cflags
make re
