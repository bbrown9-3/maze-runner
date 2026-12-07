# Maze Runner

Maze Runner is a terminal game written in C++. It builds a random maze and lets you try to escape it. Then the computer finds the shortest way out and compares your route with its own. You pick the maze size and can choose to watch the maze being built as an animation. A "seed" number lets you rebuild the exact same maze later. You walk through the maze with W/A/S/D. When you finish, the program reports how many extra steps you took compared with the best possible path.

There are two classic algorithms behind it. The maze is generated with the **recursive backtracker** (a depth-first search that uses a `stack`). This algorithm produces a "perfect" maze, which means there is exactly one route between any two points. The maze is solved with **breadth-first search** (using a `queue`), which is guaranteed to find the shortest path. Other topics covered in the code are classes and header files, 2D `vector`s, structs, input validation, dynamic memory (`new`/`delete`) and writing to a file.

## Files

| File | What it does |
|------|--------------|
| `maze.h` | Declares the `Maze` class plus the `Point` and `SolveStats` structs |
| `maze.cpp` | Maze generation, BFS solver, drawing, player movement, saving |
| `main.cpp` | The menu, user input, the play loop and the score comparison |

## How to build and run

```bash
g++ -std=c++17 -o maze_runner main.cpp maze.cpp
./maze_runner
```

On Windows, run `maze_runner.exe` instead. The animation uses ANSI escape codes, which work in Windows Terminal and in the VS Code terminal.

## Presentation video

<!-- Replace with your link -->
Video walkthrough: *[add your Google Drive / YouTube link here]*
