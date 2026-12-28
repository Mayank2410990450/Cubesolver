# 🧊 Rubik's Cube Solver (C++17)

![Rubik's Cube Solver Banner](assets/cube_banner.jpg)

A high-performance **3×3×3 Rubik's Cube Solver** written in modern **C++17** using object-oriented design, three interchangeable cube representations, classical state-space search algorithms (**DFS**, **BFS**, **IDDFS**), and **Korf's IDA\*** accelerated by a **Corner Pattern Database**.

---

## ✨ Highlights

- **3 Cube Representations** behind a single abstract `RubiksCube` base class: `3D char array`, `1D flat array`, and a compact `64-bit bitboard` — each with its own custom hash functor for `std::unordered_map`.
- **Classical Search Solvers**: Depth-First Search (`DFS`), Breadth-First Search (`BFS`), and Iterative Deepening DFS (`IDDFS`) with same-face move pruning.
- **Korf's IDA\* Solver**: Admissible heuristic search powered by a **Corner Pattern Database** ($8! \times 3^7 = 88,179,840$ states) compressed into a 4-bit packed `NibbleArray`.
- **Benchmark Performance**:
  - Consistently solves **8-move scrambles in < 3 seconds** using optimized traversal (`BFS` / `DFS` / `IDDFS`).
  - Solves **13-move scrambles in ~10.0 seconds** using **Korf's IDA\*** with corner pattern database pruning.

---

## 🏗️ Architecture

```mermaid
flowchart TD
    Base["RubiksCube (Abstract Base Class)<br/>Enums, print, scramble, corner helpers"]
    M3D["RubiksCube3dArray<br/>char cube[6][3][3] + Hash3d"]
    M1D["RubiksCube1dArray<br/>char cube[54] + Hash1d"]
    MBB["RubiksCubeBitboard<br/>uint64_t bitboard[6] + HashBitboard"]

    Base --> M3D
    Base --> M1D
    Base --> MBB

    DFS["DFSSolver"]
    BFS["BFSSolver"]
    IDDFS["IDDFSSolver"]
    IDASTAR["IDAstarSolver"]

    M3D --> DFS
    M1D --> BFS
    MBB --> IDDFS
    MBB --> IDASTAR

    PDB["CornerPatternDatabase<br/>NibbleArray + PermutationIndexer"]
    MAKER["CornerDBMaker<br/>BFS Builder"]
    MAKER --> PDB
    PDB --> IDASTAR
```

---

## 🧮 Corner Pattern Database & Korf's IDA\*

![Corner Pattern Database Net](assets/corner_pdb.jpg)

A 3×3×3 Rubik's Cube has 8 corners that can be permuted in $8!$ ways and oriented in $3^7$ valid ways (the 8th corner's orientation is uniquely determined by the other 7):

$$\text{Total Corner States} = 8! \times 3^7 = 40,320 \times 2,187 = 88,179,840$$

- **`PermutationIndexer<8>`**: Uses Lehmer codes and factoradic place values to rank any corner permutation in $O(N)$ time.
- **`NibbleArray`**: Packs two 4-bit heuristic distances (`0–15`) per byte, cutting memory footprint in half (~48 MB on disk).
- **Admissibility**: Because solving the entire cube requires at least as many moves as solving just the corners, $h(n) = \text{CornerPDB}[n]$ never overestimates the true distance — guaranteeing optimal pruning in **Korf's IDA\***.
- **Evaluation Function**: $f(n) = g(n) + h(n)$, where $g(n)$ is the depth from the start state and $h(n)$ is the lookup from the corner pattern database.

---

## 📊 Solver Comparison

| Algorithm | Data Structure(s) | Optimal? | Memory | Typical Depth |
| :--- | :--- | :---: | :---: | :--- |
| **DFS** | Recursion stack, `vector` | No | $O(d)$ | Up to 8 moves |
| **BFS** | `queue`, `unordered_map` | Yes | $O(b^d)$ | Up to 7–8 moves |
| **IDDFS** | Iterative DFS stack, `vector` | Yes | $O(d)$ | Up to 8 moves |
| **Korf's IDA\*** | `priority_queue`, `unordered_map`, Corner PDB | Yes | Low | **13+ moves** |

---

## 📁 Project Structure

```text
cubesolver/
├── assets/
│   ├── cube_banner.jpg                 # Project banner illustration
│   └── corner_pdb.jpg                  # Corner Pattern Database cross-net illustration
├── Model/
│   ├── RubiksCube.h / RubiksCube.cpp   # Abstract base class (enums, print, scramble, corners)
│   ├── RubiksCube3dArray.h             # 6x3x3 char array representation + Hash3d
│   ├── RubiksCube1dArray.h             # 54-char flat array representation + Hash1d
│   └── RubiksCubeBitboard.h            # 6 x uint64_t bitboard representation + HashBitboard
├── Solver/
│   ├── DFSSolver.h                     # Depth-limited DFS with same-face pruning
│   ├── BFSSolver.h                     # Shortest-path BFS using queue + unordered_map
│   ├── IDDFSSolver.h                   # Iterative Deepening DFS
│   └── IDAstarSolver.h                 # Korf's IDA* with Corner Pattern Database
├── PatternDatabases/
│   ├── NibbleArray.h / .cpp            # 4-bit packed heuristic storage
│   ├── math.h / .cpp                   # Factorial, pick, choose utilities
│   ├── PermutationIndexer.h            # O(N) Lehmer-code permutation ranker
│   ├── PatternDatabase.h / .cpp        # Base PDB with binary file load/save
│   ├── CornerPatternDatabase.h / .cpp  # 8! * 3^7 corner state indexer
│   └── CornerDBMaker.h / .cpp          # BFS generator for corner PDB
├── main.cpp                            # Benchmark & demo runner
├── CMakeLists.txt
├── Makefile
└── .gitignore
```

---

## 🛠️ Build & Run

### Using `g++`
```bash
g++ -std=c++17 -O2 -o rubiks_cube_solver \
  main.cpp \
  Model/RubiksCube.cpp \
  PatternDatabases/NibbleArray.cpp \
  PatternDatabases/math.cpp \
  PatternDatabases/PatternDatabase.cpp \
  PatternDatabases/CornerPatternDatabase.cpp \
  PatternDatabases/CornerDBMaker.cpp
```

### Using CMake
```bash
cmake -B build -S .
cmake --build build --config Release
```

### Running the Solvers
```bash
# Run DFS, BFS, and IDDFS demos
./rubiks_cube_solver

# One-time: build the Corner Pattern Database and run Korf's IDA* on a 13-move scramble
./rubiks_cube_solver --generate-db --idastar

# Subsequent runs (reuses the saved cornerDepth5V1.txt database)
./rubiks_cube_solver --idastar
```

---

## 📜 License

MIT License — feel free to explore, fork, and extend (e.g., adding edge pattern databases or a 3D visualizer).
