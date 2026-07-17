# 🐀 Rat in a Maze Backtracking Simulator & CP Solver

A premium C++ implementation of the classic **Rat in a Maze** backtracking problem. This project serves a dual purpose:
1. **Competitive Programming (CP) Template:** A highly optimized, submission-ready C++ code (`solution.cpp`) for platforms like GeeksforGeeks, Coding Ninjas, etc.
2. **Interactive Visualizer:** A terminal-based backtracking simulator (`main.cpp`) that visually demonstrates the search, decision-making, and backtracking steps in real-time using ANSI terminal coloring.

---

## 📖 The Problem

Given an $N \times N$ grid representing a maze, a rat starts at the top-left cell $(0, 0)$ and must find paths to the destination bottom-right cell $(N-1, N-1)$.

### Rules:
* A cell with value `1` is open, while `0` represents a wall.
* The rat can move in four directions: **Down (D)**, **Left (L)**, **Right (R)**, and **Up (U)**.
* The rat cannot visit the same cell twice in a single path.
* The output paths must be sorted lexicographically (e.g., `DDRR` comes before `DRDR`).

---

## ⚡ The Algorithm: Backtracking

Backtracking is a systematic way of searching the solution space by building a path step-by-step and turning back (backtracking) as soon as it is determined that the path cannot lead to a valid solution.

### How it works in this implementation:
1. **Explore lexicographically:** Try moving **Down**, **Left**, **Right**, and then **Up** (alphabetical order ensures lexicographically sorted output).
2. **Validate:** At each move, check if the cell is within bounds, is open (`1`), and hasn't been visited in the current path.
3. **Recurse:** If valid, mark the cell as visited, append the direction letter to the path, and make a recursive call to search from the new cell.
4. **Backtrack:** If a path reaches a dead-end or the exit, undo the last decision (mark the cell as unvisited and remove the direction letter from the path) so it can be evaluated for other path options.

### Complexity Analysis:

| Metric | Complexity | Rationale |
|---|---|---|
| **Time Complexity** | $\mathcal{O}(3^{N^2})$ | At each cell, there are at most $3$ choices (excluding the cell we just came from). |
| **Space Complexity** | $\mathcal{O}(N^2)$ | Maximum depth of the recursion stack is $N^2$ (when visiting every cell). |

---

## 🎮 Interactive Visualizer

The interactive visualizer (`main.cpp`) displays the backtracking search step-by-step in your terminal. 

### Visual Legend:
* <span style="color:#ff3333">**#** (Red)</span>: Walls/obstacles.
* <span style="color:#33ffff">**.** (Cyan)</span>: Unvisited open paths.
* <span style="color:#33ff33">*** (Green)</span>: Active path being explored.
* <span style="color:#3366ff">**x** (Blue)</span>: Visited cells that led to dead-ends (backtracked).
* <span style="color:#ffff33">**R** (Yellow)</span>: Current position of the Rat.
* <span style="color:#33ff33">**S / E** (Green)</span>: Start $(0, 0)$ and Exit $(N-1, N-1)$.

---

## 🚀 How to Compile & Run

Make sure you have a C++ compiler installed (supporting C++17 or later).

### 1. Running the Interactive Visualizer

Compile the visualizer:
```bash
g++ -std=c++17 main.cpp -o visualizer
```

Run the visualizer:
```bash
./visualizer
```

### 2. Testing the CP Solver

Compile the CP solver:
```bash
g++ -O3 solution.cpp -o solver
```

Create a sample input file (e.g., `input.txt`):
```text
1
4
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1
```
*(First line: number of testcases. Second line: size $N$ of maze. Next $N$ lines: $N \times N$ grid).*

Run the solver:
```bash
./solver < input.txt
```

Expected Output:
```text
DDRDRR DRDDRR
```

---

## 🛠️ Project Structure
* [solution.cpp](file:///Users/adityasingh/Zorvyn/Tic-Tac-Toe/N-Queen/Rat-in-Maje/solution.cpp): Submission-ready competitive programming code.
* [main.cpp](file:///Users/adityasingh/Zorvyn/Tic-Tac-Toe/N-Queen/Rat-in-Maje/main.cpp): Source code for the interactive terminal simulation.
