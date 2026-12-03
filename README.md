*This project has been created as part of the 42 curriculum by `<aabufarw>`, `<reabdall>`.*
# push_swap


## Description

`push_swap` is a collaborative algorithmic project in C from the 42 curriculum. The goal is to sort a stack of unique integers (`stack_a`) in ascending order using an auxiliary stack (`stack_b`) and a restricted set of stack manipulation instructions, while minimizing the total number of operations.

Because different input sizes and levels of disorder benefit from different sorting approaches, this implementation combines three distinct strategies—**Selection Sort**, **Chunk Sort**, and **Radix Sort**—alongside an **adaptive mode** that selects the most suitable algorithm based on the input's initial disorder ratio.

## Allowed Operations

| Instruction | Description | 
| ----- | ----- | 
| `sa` | Swap the first 2 elements at the top of `stack_a`. | 
| `sb` | Swap the first 2 elements at the top of `stack_b`. | 
| `ss` | `sa` and `sb` at the same time. | 
| `pa` | Take the first element at the top of `stack_b` and put it at the top of `stack_a`. | 
| `pb` | Take the first element at the top of `stack_a` and put it at the top of `stack_b`. | 
| `ra` | Shift up all elements of `stack_a` by 1 (first element becomes last). | 
| `rb` | Shift up all elements of `stack_b` by 1 (first element becomes last). | 
| `rr` | `ra` and `rb` at the same time. | 
| `rra` | Shift down all elements of `stack_a` by 1 (last element becomes first). | 
| `rrb` | Shift down all elements of `stack_b` by 1 (last element becomes first). | 
| `rrr` | `rra` and `rrb` at the same time. | 

## Instructions

### Compilation

Clone the repository and build the project using the provided `Makefile`:

```
make        # Compiles the push_swap executable
make clean  # Removes object files
make fclean # Removes object files and the executable
make re     # Recompiles the project from scratch

```

### Execution

Run `./push_swap` followed by a list of integers (either as separate arguments or as a single quoted string):

```
# Default execution (adaptive strategy)
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"

# Force a specific sorting strategy or enable benchmark mode
./push_swap --simple 5 4 3 2 1
./push_swap --medium 42 12 89 3 17
./push_swap --complex 100 50 25 75 10
./push_swap --adaptive --bench 4 67 3 87 23

```

### Available Flags

| Flag | Behavior | 
| ----- | ----- | 
| `--simple` | Forces the $O(n^2)$ Selection Sort strategy. | 
| `--medium` | Forces the $O(n\sqrt{n})$ Chunk Sort strategy. | 
| `--complex` | Forces the $O(n \log n)$ Radix Sort strategy. | 
| `--adaptive` | (Default) Computes the input disorder ratio and selects the optimal strategy automatically. | 
| `--bench` | Outputs diagnostic metrics (disorder percentage, selected strategy, total operations, and per-operation counts) to `stderr` while keeping standard instructions on `stdout`. | 

### Testing & Verification

```
# Count the number of operations on 100 random numbers
ARG=$(shuf -i 1-1000 -n 100 | tr '\n' ' '); ./push_swap $ARG | wc -l

# Verify sorting correctness with the provided 42 checker binary
ARG=$(shuf -i 1-1000 -n 500 | tr '\n' ' '); ./push_swap $ARG | ./checker_linux $ARG

```sh
ARG="4 67 3 87 23"
./push_swap $ARG | ./checker_linux $ARG
```

The checker should return `OK`.

To save benchmark statistics separately while checking the operations:

```sh
./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

To test 500 unique random numbers on Linux:

```sh
ARG=$(shuf -i 0-9999 -n 500)
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
```

## Technical Choices & Algorithms

### Data Structure & Coordinate Compression (Indexing)

* **Stacks:** Both `stack_a` and `stack_b` are implemented as linked lists supporting $O(1)$ top insertions/removals and efficient rotations.

* **Value Normalization:** Before sorting, raw integer inputs (including negative numbers and full `INT_MIN` to `INT_MAX` values) are mapped to zero-based rank indices ($0$ to $n - 1$) based on their sorted order. This allows bitwise operations in Radix Sort and clean range boundaries in Chunk Sort.

### Disorder Metric & Adaptive Selection

Before executing any moves, the program computes the disorder ratio by comparing the number of inverted pairs ($i < j$ where $a[i] > a[j]$) against the total number of possible pairs $\frac{n(n - 1)}{2}$:

$$
\text{Disorder} = \frac{\text{Inverted Pairs}}{\text{Total Pairs}} \in [0.0, 1.0]
$$

* **Low Disorder (**$\text{disorder} < 0.2$**) or Small Inputs (**$n \le 5$**):** Uses Selection Sort (with dedicated minimal-move routines for small inputs).

* **Medium Disorder (**$0.2 \le \text{disorder} < 0.5$**):** Uses Chunk Sort.

* **High Disorder (**$\text{disorder} \ge 0.5$**):** Uses Radix Sort.

### Sorting Strategies

1. **Simple Strategy — Selection Sort (**$O(n^2)$**):**

   * Iteratively scans `stack_a` to select the node with the minimum index (`find_min` and `min_position`).

   * Rotates that minimum element to the top of `stack_a` using the shortest path (`ra` if `pos <= size / 2`, otherwise `rra` for `size - pos` steps) and pushes it onto `stack_b` (`pb`) until `stack_a` is completely empty.

   * Pushes all elements back from `stack_b` to `stack_a` (`pa`) until `stack_b` is empty.

   * **Justification:** Classic $O(n^2)$ selection approach with shortest-path rotation optimization, keeping control flow minimal and predictable for small or low-disorder inputs.

2. **Medium Strategy — Square-Root Chunk Sort (**$O(n\sqrt{n})$**):**

   * Computes an integer ceiling approximation of $\sqrt{n}$ (`chunk_size`) to define contiguous index windows `[low, low + count)`, clamping the final chunk width (`count = n - low`) when $n$ is not evenly divisible.

   * For each chunk, scans `stack_a`: elements falling within `[low, low + size)` are pushed to `stack_b` (`pb`), and elements in the lower half of the active chunk (`index < low + size / 2`) are rotated to the bottom of `stack_b` (`rb`), creating a butterfly-like distribution; elements outside the active window are rotated via `ra`.

   * Once all chunks are pushed to `stack_b`, iterates downward from index `n - 1` to `0`, locates each target index (`find_position`), brings it to the top of `stack_b` via the shortest path (`rb` when `pos <= len / 2`, otherwise `rrb`), and pushes it back to `stack_a` (`pa`).

   * **Justification:** Partitioning into $\approx \sqrt{n}$ chunks and pre-splitting each chunk around its midpoint significantly reduces rotation overhead on medium-sized datasets compared to pure $O(n^2)$ scanning.

3. **Complex Strategy — Binary Radix Sort (**$O(n \log n)$**):**

   * Operates bitwise on the normalized non-negative indices from the Least Significant Bit (LSB) to the Most Significant Bit (MSB).

   * For each bit position, iterates through `stack_a`: elements with a `0` bit are pushed to `stack_b` (`pb`), while elements with a `1` bit stay in `stack_a` via `ra`. After scanning all elements, everything in `stack_b` is pushed back to `stack_a` (`pa`).

   * **Justification:** Guarantees predictable $O(n \log n)$ scaling without worst-case quadratic degradation on large, heavily disordered inputs.


## Contributions & Team Collaboration

This project was developed collaboratively by both team members. We worked together on understanding the project requirements, designing the program structure, implementing and optimizing the sorting algorithms, and testing the program.

Both members contributed to debugging, improving performance, managing memory, and ensuring compliance with the 42 Norm. We regularly reviewed each other's code, discussed technical decisions, and shared responsibility for the final implementation.

Through this collaboration, we improved our understanding of sorting algorithms, algorithmic complexity, linked lists, memory management, problem-solving, and teamwork.


## Resources

### References & Documentation

* **42 `push_swap` Subject PDF** — Official specification for allowed stack operations, error handling, complexity benchmarks, and flag requirements.

* **Sorting Algorithms & Complexity:**

  * Small-Stack & Selection Optimization — *Push_Swap: The least amount of moves with two stacks*

  * Radix Sort on Two Stacks — *Push_swap Radix Sort Tutorial*

  * Chunk Partitioning Strategies — *42 Push_swap Optimization Guide*

* **Testing & Visualization Tools:**

  * `push_swap_visualizer` — Graphical visualization of stack rotations and algorithm behavior.

  * `valgrind` — Memory leak and invalid memory access verification.

### AI Usage Disclosure

* **Scope of Use:** AI tools were used strictly as a learning and documentation aid—specifically to clarify Big-O time/space complexity trade-offs between chunk sizing and bitwise radix passes, brainstorm edge cases for input parsing, and format project documentation.

* **Verification:** All C source code, stack operations, and sorting logic were written, traced, and peer-reviewed manually by both team members.