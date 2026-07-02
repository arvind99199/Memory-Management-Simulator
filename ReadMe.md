Memory Management Simulator

A simple Memory Management Simulator written in C that demonstrates how dynamic memory allocation works inside an operating system. The project implements a custom memory allocator using a linked list and simulates heap expansion when available memory is exhausted.

Features
First Fit memory allocation strategy
Block Splitting to minimize internal fragmentation
Coalescing (merging adjacent free blocks)
Dynamic heap expansion (OS memory request simulation)
Multiple memory allocations and deallocations
Heap visualization after operations
Algorithms Used
First Fit Allocation

The allocator traverses the heap and allocates memory from the first free block that is large enough to satisfy the request.

Block Splitting

If a free block is larger than the requested size, it is split into:

Allocated block
Remaining free block

This reduces wasted memory.

Coalescing

Whenever memory is freed, adjacent free blocks are merged into a single larger block to reduce external fragmentation.

Heap Expansion

If no suitable free block exists, the allocator simulates requesting additional memory from the operating system and extends the heap.

Data Structure
+---------+      +---------+      +---------+
| Block 1 | ---> | Block 2 | ---> | Block 3 | ---> NULL
+---------+      +---------+      +---------+

Each block stores:
- Size
- Allocation status (Free/Used)
- Pointer to next block
Project Structure
Memory-Management-Simulator/
│
├── memory_manager.c
└── README.md
Menu
1. Allocate Memory
2. Free Memory
3. Display Heap
4. Exit
Example

Initial Heap

[Size:500 | Free]

Allocate 200

[Size:200 | Used] -> [Size:300 | Free]

Allocate 100

[Size:200 | Used] -> [Size:100 | Used] -> [Size:200 | Free]

Free last allocation

[Size:200 | Used] -> [Size:300 | Free]

If memory is insufficient

Allocator: Memory insufficient!
Allocator: malloc was about to fail...
Allocator: Requesting OS for more memory...

OS: Granted additional memory.
Allocator: New memory block added to heap.
Concepts Demonstrated
Dynamic Memory Allocation
Heap Management
Linked Lists
Memory Fragmentation
Internal Fragmentation
External Fragmentation
Operating System Memory Management
First Fit Allocation
Block Splitting
Coalescing
Future Improvements
Best Fit allocation
Worst Fit allocation
Next Fit allocation
Buddy Memory Allocation System
Paging simulation
Segmentation simulation
Memory compaction
Allocation statistics and fragmentation analysis
Technologies
C
Standard C Library (stdio.h, stdlib.h)
Learning Outcome

This project was developed to gain a deeper understanding of how operating systems manage heap memory, perform dynamic allocation, reduce fragmentation using block splitting and coalescing, and request additional memory when the heap becomes full.