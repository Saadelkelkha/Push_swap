*This activity has been created as part of the 42 curriculum by sel-kelk, asoufi*

# Push_swap

An optimized integer sorting project developed as part of the 42 curriculum. The goal of **push_swap** is to sort a stack of integers in ascending order using a second auxiliary stack and a limited set of allowed operations, while minimizing the total number of operations.

---

## Description

`push_swap` is a performance-oriented C project. Given a list of integers as arguments, the program generates and displays a sequence of stack operations that sorts the numbers in ascending order.

The project uses two stacks:

- **Stack A:** Contains the initial unsorted integers.
- **Stack B:** An auxiliary stack used during the sorting process.

### Allowed Operations

- **Swap (`sa`, `sb`, `ss`):** Swap the top two elements of Stack A, Stack B, or both.
- **Push (`pa`, `pb`):** Move the top element from one stack to the other.
- **Rotate (`ra`, `rb`, `rr`):** Move the top element to the bottom of the stack.
- **Reverse Rotate (`rra`, `rrb`, `rrr`):** Move the bottom element to the top of the stack.

---

## Instructions

### Compilation

The project is compiled using the root `Makefile`, which builds the required internal libraries and the `push_swap` executable.

```bash
make        # Compile the project
make clean  # Remove object files
make fclean # Remove object files and executable
make re     # Clean and rebuild everything
```

The project is compiled with:

```bash
-Wall -Wextra -Werror
```

### Execution

Pass integers as separate arguments or as a quoted string:

```bash
./push_swap 4 67 3 87 23

./push_swap "4 67 3 87 23"
```

### Strategy Flags

The program supports the following strategy-selection and diagnostic flags:

| Flag | Description | Target Complexity |
|---|---|---|
| `--simple` | Selection Sort for small inputs | \(O(n^2)\) |
| `--medium` | Chunk-based sorting strategy | \(O(n\sqrt{n})\) |
| `--complex` | Bitwise Radix Sort | \(O(n\log n)\) |
| `--adaptive` | Selects a strategy based on input disorder | Adaptive |
| `--bench` | Displays disorder and operation statistics on `stderr` | Diagnostic |

The default strategy is `--adaptive`.

### Examples

```bash
# Default adaptive strategy
./push_swap 3 1 2

# Select a specific strategy
./push_swap --simple 3 1 2
./push_swap --medium 5 1 4 2 3
./push_swap --complex 45 12 89 3 22 100 7

# Display benchmark information
./push_swap --bench 4 67 3 87 23
```

### Validation with the 42 Checker

You can verify the generated operations using `checker_linux`:

```bash
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG
```

The checker should return `OK` when the operations correctly sort the stack.

---

## Algorithm Justifications

To handle different input sizes and disorder levels, `push_swap` implements four complementary sorting strategies.

### 1. Simple Strategy — \(O(n^2)\)

**Target:** Very small inputs (up to 5 elements).

**Mechanism:**

- Finds the position of the minimum element in Stack A.
- Rotates or reverse-rotates it to the top.
- Pushes it to Stack B.
- Repeats until the remaining elements can be sorted efficiently.
- Pushes the elements back to Stack A.

For three elements, a dedicated sorting procedure can sort the stack in at most three operations.

**Justification:**

For small inputs, the quadratic complexity is acceptable. The simplicity of the algorithm also makes it easy to understand and maintain.

### 2. Medium Strategy — \(O(n\sqrt{n})\)

**Target:** Medium-sized inputs (approximately 10 to 100 elements).

**Mechanism:**

- Uses coordinate compression to map the original values to ranks in the range \([0,n-1]\).
- Divides the ranks into approximately \(\sqrt{n}\) chunks.
- Finds elements belonging to the current chunk in Stack A.
- Uses rotations and reverse rotations to bring selected elements to the top.
- Pushes selected elements to Stack B.
- Retrieves elements from Stack B in descending order to rebuild Stack A in ascending order.

**Justification:**

Chunk-based sorting reduces unnecessary rotations by processing groups of nearby ranks instead of searching for elements in a completely unrestricted range.

### 3. Complex Strategy — \(O(n\log n)\)

**Target:** Large inputs, especially 500 elements.

**Mechanism:**

Uses a non-comparative algorithm called **Bitwise LSD Radix Sort**, operating on compressed indices.

The algorithm examines bits from the least significant bit to the most significant bit.

For each bit position:

- If the current element's bit is `0`, it is pushed from Stack A to Stack B.
- If the bit is `1`, it is rotated within Stack A.
- After processing all elements, everything in Stack B is pushed back to Stack A.

The number of passes depends on the number of bits required to represent the largest compressed index:

\[
k = \lceil \log_2(n) \rceil
\]

**Justification:**

Radix Sort provides predictable \(O(n\log n)\) complexity for this implementation and performs consistently regardless of the initial input order.

### 4. Adaptive Strategy

**Mechanism:**

The adaptive strategy calculates the initial disorder of Stack A before sorting.

The disorder metric is defined as:

\[
D = \frac{\text{Number of Inversions}}{\frac{n(n-1)}{2}}
\]

An inversion is a pair of elements that are in the wrong relative order.

The result ranges from `0` to `1`:

- `0`: The stack is already sorted.
- `1`: The stack is in reverse order.

**Strategy Selection:**

| Disorder | Selected Strategy |
|---|---|
| \(D < 0.20\) | Simple |
| \(0.20 \leq D < 0.50\) | Medium |
| \(D \geq 0.50\) | Complex |

**Justification:**

The adaptive strategy uses the initial arrangement of the elements to choose an appropriate sorting algorithm instead of applying the same strategy to every input.

---

## Learner Contributions

| Learner Login | Contributions |
|---|---|
| **sel-kelk** | Internal libraries (`Libft`, `Printf`, `DPrintf`); argument parsing, tokenization, and numeric validation; stack operations (`push`, `swap`, `rotate`, `reverse_rotate`); root `Makefile` structure and build rules. |
| **asoufi** | Sorting algorithms (`simple_sort.c`, `medium_sort.c`, `complex_sort.c`); disorder calculation and adaptive strategy (`disorder.c`, `adaptive_sort.c`); coordinate compression (`coordinate_compression.c`); benchmark statistics (`benchmark.c`). |

---

## Resources & AI Usage

### References

- **42 Push_swap Subject:** Official project specifications and evaluation requirements.
- **Introduction to Algorithms (CLRS):** Reference for Selection Sort and Radix Sort concepts.
- **Competitive Programming Handbook — Antti Laaksonen:** Reference for coordinate compression techniques.

### Artificial Intelligence Usage

AI assistance was used as an educational and diagnostic tool during project development.

Its use included:

- **Code Auditing and Bug Diagnosis:** Identifying potential operator-precedence issues in bitwise expressions and off-by-one errors in rotation loops.
- **Algorithm Understanding:** Explaining sorting strategies, complexity, and data-structure behavior.
- **Documentation:** Assisting with README organization, Markdown formatting, and reviewing project requirements.

All implementation decisions, source-code development, testing, and final debugging were carried out by the learners, who are responsible for understanding and defending their work.
