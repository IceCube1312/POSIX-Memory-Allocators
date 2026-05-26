# Posix Virtual Memory Allocators for unix like systems
This repository contains two distinct allocation architectures built to explore POSIX systems programming, memory geometry, and resource management.
These call `mmap` to grow the virtual heap and do not deal with the legacy heap and related calls.

---
## 1. Binary Buddy Allocator
A high performance allocator which uses a segregated list divided into powers of 2. 
Basically it divides the memory block available in half till it gets as close to the memory size requested and returns that. There is significant internal fragmentation but that is the cost we pay for performance.

### Features: 
- Initializes the heap with 4 Gigabytes of memory with `MAP_NORESERVE` to not reserve swap space, therefore it only maps memory when we actually write something to it.
- Used the magic byte flag to check if the memory location corrupted and it also doubles as a bool inuse flag.
- Used `__builtin_clzll` which is a builtin gcc function which gives us the number of leading zeros, inadvertently allows us to calculate the logarithm of the block size in O(1).
- Calculate the buddy (the other half) of the block for coalescing via bit wise XOR math. It takes the relative address to the base memory and performs the XOR operation with the size of the block to get its buddy.

### Tests modules: 
- **Mass Allocation:** Allocating thousands of randomly sized memory blocks.
- **Fragmenting:** Intentionally maximizing the heap fragmentation by freeing even lists.
- **Reallocating in the fragmented heap*
- **Freeing:** Freeing the entire lists and displaying the perfectly coalesced 4GB block.
---
## 2. Standard First Fit allocator
Standard textbook first fit allocator made using a single doubly linked free-list. Learning experiment.

### Features:
- Calls mmap to add page aligned (4kb) memory to the free list in case no viable block is found.
- Minimizes internal fragmentation by splitting blocks into the size of the memory requested.