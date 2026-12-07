# Memory Maps and Analysis

## 1. Stack Example

The program calls walk_stack at depths 0, 1, 2, and 3. Each call has its own stack frame.
Each frame contains the parameters depth and max_depth, and the local variable marker.
Each call to dump_frame creates another frame. It contains local_int, local_buf, and p_local.
p_local stores the address of local_int in the same dump_frame call. It does not allocate memory.

The output shows different addresses for each recursive call. The addresses decrease as depth increases in this run. C does not guarantee this stack direction.
The calls return in reverse order: depth 3, then 2, then 1, then 0.
Local variables remain alive until their function returns. After return, their storage can be reused.

| Variable | Storage | Lifetime |
|---|---|---|
| depth and max_depth | Stack | Until the walk_stack call returns |
| marker | Stack | Until the walk_stack call returns |
| local_int and local_buf | Stack | Until dump_frame returns |
| p_local | Stack | Until dump_frame returns |

## 2. Heap Example

person_new allocates a Person structure. It then allocates a separate character array for the name.
Alice and Bob each have one heap structure and one heap name allocation.
The alice and bob pointer variables are local variables in main. They are stored on the stack.
Each Person structure is stored on the heap. Its name pointer refers to a second heap allocation.

| Object | Storage | Reference |
|---|---|---|
| alice and bob | Stack | Hold structure addresses |
| Person structures | Heap | Referenced by alice and bob |
| Name strings | Heap | Referenced by each structure name field |
| p, len, and i in person_new | Stack | Local to person_new |

The program frees Bobs name and then Bobs structure.
For Alice, person_free_partial frees only the structure. It does not free the name allocation.
Alices name allocation is therefore leaked. The program loses its pointer to that allocation.
Correct cleanup must free alice->name before freeing alice.

## 3. Aliasing Example

make_numbers allocates five integers on the heap. Their initial values are 0, 11, 22, 33, and 44.
The pointer a receives the returned address. The statement b = a copies that address.
Both pointers refer to the same allocation. They do not refer to separate arrays.
The output before free shows that a and b have the same address.

| Object | Storage | State |
|---|---|---|
| a and b | Stack | Both point to the same allocation before free |
| n and i | Stack | Local integer variables |
| arr | Stack | Local pointer in make_numbers |
| Integer array | Heap | Allocated by malloc |

free(a) releases the shared allocation. It does not clear a or b.
Both pointers are dangling after the call. Reading b[2] and writing b[3] access freed memory.
These operations have undefined behavior. Their results are not reliable.
Setting a to NULL alone does not clear b. Every alias must be handled so it cannot be used after free.

## 4. Review of an AI Explanation

Initial explanation: After free(a), only a becomes invalid. Pointer b still points to the array.

Correction: This explanation is wrong. The assignment b = a copies the address. Both pointers refer to one allocation.
free(a) releases that allocation. The value stored in b does not change, but b is now dangling.
Any read or write through b after free is invalid and has undefined behavior.

## 5. Build Observation

The supplied Makefile uses -Werror. The compiler reports use-after-free warnings in aliasing_example.c.
The build stops because the program reads and writes through b after freeing the shared allocation through a.
The stack and heap examples compiled and ran. Their output supports the memory maps in this report.

## 6. Key Findings

- Function parameters and automatic local variables use stack storage.
- Recursive calls have separate stack frames.
- malloc creates heap allocations.
- A stack pointer can refer to an object on the heap.
- Multiple pointers can refer to the same heap allocation.
- free releases an allocation. It does not clear aliases.
- Free nested allocations before freeing the structure that contains their pointers.
