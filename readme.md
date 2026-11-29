# BizVault — Business Document Archive

**Course:** CS2003 Data Structures & Algorithms  
**Student:** Amina Attas — 24i-5124  
**Date:** November 29, 2026

---

## Project Overview

BizVault is a console and Qt GUI application that manages a business document archive. It compresses files with Huffman coding, detects duplicates via content fingerprinting, indexes documents in an AVL tree, caches recent files in an LRU cache, tracks document references via a directed graph (BFS/DFS), and benchmarks sorting/searching algorithms. All data structures are hand-written in C++ — no STL containers are used for the graded logic.

---

## Module Coverage (all four mandatory modules)

| Module | Topics Implemented |
|---|---|
| **1. Linear Structures** | `ArrayBuffer` (dynamic array), `DoublyLinkedList`, `UndoStack` (stack), `JobQueue` (queue) |
| **2. Hierarchical Structures** | `MinHeap` (priority queue), Huffman binary tree, `AVLTree` with LL/RR/LR/RL rotations |
| **3. Graph Algorithms** | Adjacency list, BFS (`related` command), DFS (`audit` command), `FingerprintTable` (hash table) |
| **4. Benchmarking & Searching** | Bubble/Insertion/Merge/Quick sort, linear/binary search, structure lookup comparison benchmark, 7+ recursive functions (merge sort, quick sort, DFS, Huffman traversal, AVL traversal, binary search, tree destruction) |

---

## Architecture

Modules are in separate folders under `src/`:


`all.cpp` is a build convenience for Dev-C++ with TDM-GCC. Each module retains its own `.h` and `.cpp` file. The architecture is fully modular.

---

## Files in Submission

| File / Folder | Description |
|---|---|
| `src/` | Modular console version |
| `main_gui.cpp` | Qt GUI version (5 tabs) |
| `tests/` | 4 unit test files, 116 tests total, all pass |
| `README.md` | This file |

---

## How to Build and Run

### Console version (Dev-C++)
1. Open Dev-C++
2. **File → New → Project → Console Application → C++**
3. Name: `bizvault_final`
4. Delete the auto-generated `main.cpp` from the project tree
5. Right-click project → **Add to Project** → select **only** `src/all.cpp`
6. **Ctrl+F11** (Rebuild All) → **F11** (Run)

### Console version (command line)
```bash
g++ -std=c++17 -Isrc src/all.cpp -o bizvault
./bizvault

add <name> <content>       add document (inline text)
addfile <name> <path>      add document from file on disk
compress <id>              Huffman compress and verify
update <id> <content>      replace content (inline)
updatefile <id> <path>     replace content from file
list                       list all documents (AVL inorder, sorted)
search <id>                lookup document by ID
relate <from> <to>         add reference edge
related <id>               BFS related documents
audit <id>                 DFS max dependency depth
undo                       undo last action
queue                      show pending jobs
bench                      run all benchmarks
help                       show this menu
quit                       exit


Benchmark Results
Sorting 5,000 random integers:

Algorithm	Complexity	Time
Bubble sort	O(n²) / Ω(n)	~100 ms
Insertion sort	O(n²) / Ω(n)	~33 ms
Merge sort	Θ(n log n)	~4 ms
Quick sort	O(n log n) average	~1 ms
Searching 100,000 sorted integers (last element):

Algorithm	Complexity	Time
Linear search	O(n)	~1 ms
Binary search	O(log n)	~0 ms
Structure lookup comparison (10,000 operations):

Structure	Time
AVL search	~8 ms
Hash lookup	~5 ms
Linear search	~2500 ms
Merge sort is ~25× faster than bubble sort on random data — confirms O(n²) vs O(n log n). Hash lookup is O(1) average; AVL is O(log n) — both are dramatically faster than O(n) linear search.

Inclusion / Exclusion Rationale
Topic	Decision	Justification
Doubly linked list	Included	LRU cache needs O(1) tail eviction — singly linked list would require O(n) traversal
AVL over plain BST	Included	Sorted ID input degenerates a plain BST to O(n); AVL rotations guarantee O(log n) height
Min-heap	Included	Huffman greedy algorithm needs O(log k) extract-min repeatedly
Max-heap	Excluded	No max-priority business need in this domain
BFS	Included	Level-order reachability — audit blast radius
DFS	Included	Recursive chain depth — deepest dependency
Dijkstra	Excluded	Document references are unweighted; BFS gives shortest path in O(V+E)
Bellman-Ford	Excluded	No negative-weight edges in document references
Prim / Kruskal MST	Excluded	No minimum-spanning business need
B-Tree	Excluded	In-memory AVL is sufficient; B-Tree is designed for disk-based indexes
Group Members
This project was completed individually with instructor approval.

Member	Roll Number	Module Ownership
Amina Attas	24i-5124	All four modules (Linear, Hierarchical, Graph, Benchmarking)
Note: All modules — linear structures, hierarchical structures, graph algorithms, and benchmarking — were designed, implemented, tested, and documented by the sole member listed above.

AI Usage Disclosure
AI assistance was used for project planning, code review during development, and drafting this README's structure. All code was written, tested, and verified by me. Every data structure (linked list, LRU cache, stack, queue, dynamic array, min-heap, Huffman tree, AVL tree, graph, hash table) and every algorithm (4 sorts, 2 searches, BFS, DFS, recursion) was implemented by me and verified against the unit tests in the tests/ folder.

Repository
GitHub: Submission Date
Submitted: November 29, 2026
