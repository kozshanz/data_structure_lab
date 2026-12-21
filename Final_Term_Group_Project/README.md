# Social Media Management System (C++17 / DSA)

A console-based **Social Media Management System** built in standard **C++17** with all core data structures implemented from scratch (no `std::priority_queue`, `std::unordered_map`, `std::stack`, `std::sort`, or `std::vector`).

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o smms
./smms
```

On Windows PowerShell:
```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o smms.exe
.\smms.exe
```

To run the automated edge-case and empirical benchmark suite directly:
```bash
./smms --test
```

## Project Layout

| File | Purpose | Complexity Highlights |
|---|---|---|
| `main.cpp` | Interactive CLI menu, simulated clock, & benchmark suite | End-to-end orchestration |
| `include/DynamicArray.hpp` | Custom resizable array container | `O(1)` amortized `push_back` |
| `include/Post.hpp` | `Post` struct & `#hashtag` normalization/parser | Deduplicated lowercase tags |
| `include/MinHeap.hpp` | Binary Min-Heap ordered by `timestamp` | `peek` `O(1)`, `insert`/`extractMin` `O(log n)` |
| `include/HashMap.hpp` | Separate-chaining Hash Map (FNV-1a) | `insertOrIncrement`/`lookup` `O(1)` avg |
| `include/MaxHeap.hpp` | Binary Max-Heap keyed by hashtag frequency | `buildHeap` `O(m)`, Top-K `O(m + K log m)` |
| `include/UndoRedoStack.hpp` | Dual LIFO stacks storing `Post` snapshots | `undo`/`redo` `O(1)` |
| `include/MergeSort.hpp` | Custom recursive Merge Sort | `O(n log n)` by timestamp or engagement |
| `include/CsvStorage.hpp` | CSV reader/writer & sample dataset generator | Creates `scheduled_posts.csv` & `published_posts.csv` |

## Datasets

On first launch, if `scheduled_posts.csv` or `published_posts.csv` are missing, the system automatically generates realistic sample datasets (10 out-of-order scheduled posts and 7 published posts). Changes are persisted back to both CSV files on **Save & Exit**.
