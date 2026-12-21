*This activity has been created as part of the 42 curriculum by sel-kelk, asoufi.*

# Push_swap

## Description

**Push_swap** is a 42 school project that consists of sorting a stack of integers using a second auxiliary stack and a limited set of predefined operations.

The objective is to sort the numbers in ascending order while minimizing the total number of operations.

The project uses different sorting strategies depending on the selected algorithm or the initial disorder of the input.

The program works with two stacks:

- **Stack A:** Contains the initial numbers and must be sorted.
- **Stack B:** Auxiliary stack used during sorting.

The available operations are:

- `sa`, `sb`, `ss`: Swap the first two elements.
- `pa`, `pb`: Push the top element from one stack to the other.
- `ra`, `rb`, `rr`: Rotate stacks upwards.
- `rra`, `rrb`, `rrr`: Rotate stacks downwards.

## Instructions

### Compilation

Compile the project using:

```bash
make
```

Clean object files:

```bash
make clean
```

Remove object files and the executable:

```bash
make fclean
```

Recompile everything:

```bash
make re
```

### Execution

Run the program with a list of integers:

```bash
./push_swap 4 2 7 1 3
```

You can also provide numbers as a single argument:

```bash
./push_swap "4 2 7 1 3"
```

### Available Strategies

The program supports four sorting strategies:

```bash
./push_swap --simple 4 2 7 1 3
./push_swap --medium 4 2 7 1 3
./push_swap --complex 4 2 7 1 3
./push_swap --adaptive 4 2 7 1 3
```

If no strategy is specified, the program uses the adaptive strategy by default.

### Benchmark

The `--bench` flag enables benchmark information.

```bash
./push_swap --bench 4 2 7 1 3
```

You can combine it with any strategy:

```bash
./push_swap --complex --bench 4 2 7 1 3
```

Benchmark information is printed to **standard error (fd 2)**, while sorting operations are printed to **standard output (fd 1)**.

The benchmark displays:

- Initial disorder percentage.
- Selected sorting strategy and its complexity.
- Total number of operations.
- Number of times each operation was executed.

### Input Validation

The program validates its input and handles:

- Invalid characters and non-numeric arguments.
- Integer overflow.
- Duplicate numbers.
- Empty or invalid input.

Invalid input displays:

```text
Error
```

## Algorithms

The project implements four sorting strategies. Their complexity is evaluated in terms of the number of Push_swap operations generated, rather than the execution time of traditional array-based sorting algorithms.

### 1. Simple Sort — O(n²)

The simple strategy uses **Selection Sort**.

The algorithm repeatedly searches for the smallest element in Stack A, brings it to the top using rotations, and pushes it to Stack B.

Once all elements have been transferred, they are pushed back to Stack A.

The implementation uses coordinate compression to assign each number a rank based on its value. This makes comparisons easier because the algorithm works with indexes instead of the original integer values.

**Why this algorithm?**

Selection Sort is simple to understand and implement. It is suitable for small inputs and inputs with relatively low disorder.

Its quadratic complexity makes it less suitable for large stacks.

### 2. Medium Sort — O(n√n)

The medium strategy uses a **Chunk Sort** approach.

The algorithm divides the compressed indexes into groups (chunks).

It searches for elements belonging to the current group, rotates Stack A to bring the nearest suitable element to the top, and pushes it to Stack B.

After transferring all elements, it repeatedly finds the largest element in Stack B and pushes it back to Stack A.

**Why this algorithm?**

Chunk Sort reduces unnecessary rotations compared with a simple selection-based approach when handling medium-sized inputs.

Dividing the numbers into groups helps organize the transfer between the two stacks and provides a balance between the number of rotations and push operations.

### 3. Complex Sort — O(n log n)

The complex strategy uses **LSD Radix Sort** with binary representation.

First, coordinate compression assigns each number an index representing its sorted position.

The algorithm then processes the binary bits of these indexes, starting from the least significant bit.

For each bit:

1. Examine the elements in Stack A.
2. If the current bit is `0`, push the element to Stack B using `pb`.
3. If the current bit is `1`, rotate Stack A using `ra`.
4. Process Stack B according to the current bit.
5. Continue with the next bit.

After processing the bits, the elements are collected back into Stack A.

The number of passes depends on the number of bits needed to represent the largest compressed index.

**Why this algorithm?**

Radix Sort provides a predictable number of passes and avoids repeatedly searching for minimum or maximum elements.

It is suitable for larger inputs because its number of operations grows approximately with the number of elements multiplied by the number of bits.

### 4. Adaptive Sort

The adaptive strategy automatically selects a sorting algorithm according to the initial disorder of Stack A.

The disorder is calculated by counting the number of pairs that are in the wrong order.

The formula is:

```text
disorder = mistakes / total_pairs
```

Where:

- `mistakes` represents the number of pairs where the earlier element is greater than the later element.
- `total_pairs` represents the total possible pairs:

```text
total_pairs = n * (n - 1) / 2
```

The strategy selection is based on these thresholds:

| Disorder | Selected algorithm | Complexity |
|---|---|---|
| Below 20% | Simple Sort | O(n²) |
| 20% to below 50% | Medium Sort | O(n√n) |
| 50% or above | Complex Sort | O(n log n) |

For inputs containing five elements or fewer, the program uses the small-stack sorting algorithm.

**Why this algorithm?**

Different inputs have different initial arrangements. A nearly sorted stack may require fewer operations with a simple algorithm, while a highly disordered stack benefits from a more scalable algorithm.

The adaptive strategy attempts to choose an appropriate algorithm based on the initial arrangement rather than always using the same sorting method.

### Bonus: Checker

The bonus implements a separate program called `checker`.

Compile it with:

```bash
make
```

Run it by providing the same initial numbers to `checker`, then piping the operations generated by `push_swap`:

```bash
./push_swap 4 2 7 1 3 | ./bonus/checker 4 2 7 1 3
```

The Checker reads instructions from standard input (FD 0), executes them on stack A and stack B, and verifies the final state.

It supports all eleven allowed operations:

- `sa`, `sb`, `ss`: Swap the first two elements.
- `pa`, `pb`: Push the top element from one stack to the other.
- `ra`, `rb`, `rr`: Rotate stacks upward.
- `rra`, `rrb`, `rrr`: Rotate stacks downward.

The Checker uses `get_next_line()` to read instructions line by line.

Each instruction is validated by `exec_instruction()`. If an instruction is invalid, the program displays `Error` and exits.

After processing all instructions:
- **OK:** Stack A is sorted in ascending order and stack B is empty.
- **KO:** The stacks do not satisfy the sorting conditions.

The Checker also validates the input numbers and rejects duplicates or invalid integer arguments.

### sel-kelk

Responsible for:

- Input parsing and validation.
- Integer and duplicate validation.
- Stack initialization and memory management.
- Stack operations (`push`, `swap`, `rotate`, and `reverse rotate`).
- Utility functions.
- `get_next_line` bonus implementation.
- `ft_dprintf` implementation.

### asoufi

Responsible for:

- Sorting algorithm design and implementation.
- Simple Sort (Selection Sort).
- Medium Sort (Chunk Sort).
- Complex Sort (Radix Sort).
- Adaptive strategy.
- Coordinate compression.
- Disorder calculation.
- Benchmark system.
- Strategy selection based on input disorder.

Both learners contributed to integrating the different components and developing the complete project.

## Resources & AI Usage

### References

 - **42 Push_swap Subject:** Official project specifications and evaluation requirements.

### AI Usage

AI assistance was used as an educational tool during project development.
