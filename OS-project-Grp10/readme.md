# Contiguous Memory Allocation (Group 10)

## Group members
| Full name | ID |
|---|---|
| [abeselom dereje] | [0123/17] |
| [Abraham Dicaha] | [0139/17] |
| [Addis Alemayehu] | [0182/17] |
| [Alelign Asmamaw] | [0254/17] |
| [Dawit Solomon] | [0820/17] |
| [Yeabkal Aliyu] | [2984/17] |

## Description
A simulator that manages a contiguous memory region (addresses 0 to MAX-1),
using a doubly linked list of blocks kept in address order.

## Files
- main.c: input, validation and command handling
- allocator.c, allocator.h: allocation, release and compaction
- stats.c, stats.h: status report
- Makefile: build rules

## Compile and run
    make
    ./allocator 1048576
    make clean

## Commands
| Command | Meaning |
|---|---|
| RQ name size F/B/W/N | Request with first, best, worst or next fit |
| RL name | Release a process |
| C | Compact holes into one |
| STAT | Show memory status |
| X | Exit |

## Additional features
- Commands and strategy letters are case-insensitive.
- Errors for bad sizes, long names, duplicate or unknown processes and invalid commands.

## Design decisions
- Each process may hold one block at a time.
- A failed request does not compact memory automatically.
- Compaction moves processes toward address 0 and keeps their order.
