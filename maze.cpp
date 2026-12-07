// maze.cpp
// Implements the Maze class declared in maze.h.

#include "maze.h"

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <queue>
#include <random>
#include <stack>
#include <thread>

using namespace std;

// Direction offsets: up, right, down, left.
// Used by both the generator (jumping 2 squares) and the solver (1 square).
const int DR[4] = {-1, 0, 1, 0};
const int DC[4] = {0, 1, 0, -1};

Maze::Maze(int w, int h, unsigned int s) {
    width = w;
    height = h;
    rows = 2 * height + 1;
    cols = 2 * width + 1;
    seed = s;

    // Start with a grid that is ALL walls. Generation will carve it out.
    grid = vector<vector<char>>(rows, vector<char>(cols, WALL));

    start = {1, 1};                    // top-left room
    goal = {rows - 2, cols - 2};       // bottom-right room
    player = start;
}

bool Maze::inBounds(int r, int c) const {
    return r > 0 && r < rows - 1 && c > 0 && c < cols - 1;
}

void Maze::pause(int milliseconds) const {
    this_thread::sleep_for(chrono::milliseconds(milliseconds));
}

void Maze::clearScreen() const {
    // ANSI escape code: clear the screen and move the cursor to the top-left.
    // Works in most modern terminals (macOS, Linux, Windows Terminal).
    cout << "\033[2J\033[H";
}

// ---------------------------------------------------------------------------
// GENERATION: Recursive backtracker (depth-first search) using a stack.
//
// 1. Start in a room and mark it visited.
// 2. Look at the neighbouring rooms (2 squares away) that are unvisited.
// 3. If there is at least one, pick one at random, knock down the wall
//    between, push the new room onto the stack and continue from there.
// 4. If there are none (dead end), pop the stack to back up.
// 5. Stop when the stack is empty: every room has been visited.
//
// Because every room is reached exactly once, the result is a "perfect" maze:
// exactly one path between any two points, and no loops.
// ---------------------------------------------------------------------------
void Maze::generate(bool animate) {
    mt19937 rng(seed);   // Mersenne Twister random number generator

    // Reset to solid walls in case generate() is called more than once.
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            grid[r][c] = WALL;
        }
    }

    stack<Point> toVisit;
    grid[start.row][start.col] = OPEN;
    toVisit.push(start);

    while (!toVisit.empty()) {
        Point current = toVisit.top();

        // Collect the directions that lead to an unvisited room.
        vector<int> options;
        for (int d = 0; d < 4; d++) {
            int nr = current.row + DR[d] * 2;
            int nc = current.col + DC[d] * 2;
            if (inBounds(nr, nc) && grid[nr][nc] == WALL) {
                options.push_back(d);
            }
        }

        if (options.empty()) {
            toVisit.pop();   // dead end: back up
            continue;
        }

        // Pick a random direction from the options.
        uniform_int_distribution<int> pick(0, (int)options.size() - 1);
        int d = options[pick(rng)];

        // Knock down the wall between the rooms, then open the new room.
        grid[current.row + DR[d]][current.col + DC[d]] = OPEN;
        Point next = {current.row + DR[d] * 2, current.col + DC[d] * 2};
        grid[next.row][next.col] = OPEN;
        toVisit.push(next);

        if (animate) {
            clearScreen();
            print(false);
            pause(15);
        }
    }

    resetPlayer();
}

// ---------------------------------------------------------------------------
// SOLVING: Breadth-first search (BFS) using a queue.
//
// BFS explores the maze in "rings": first every square 1 step from the
// start, then every square 2 steps away, and so on. That means the first
// time it reaches the goal, it has found the SHORTEST path.
//
// We remember where we came from for each square (the "parent"), then walk
// backwards from the goal to the start to recover the path.
// ---------------------------------------------------------------------------
SolveStats Maze::solve(bool animate) {
    clearPath();

    SolveStats stats = {false, 0, 0};

    vector<vector<bool>> visited(rows, vector<bool>(cols, false));
    // parent[r][c] = the square we came from to reach (r, c)
    vector<vector<Point>> parent(rows, vector<Point>(cols, {-1, -1}));

    queue<Point> frontier;
    frontier.push(start);
    visited[start.row][start.col] = true;

    while (!frontier.empty()) {
        Point current = frontier.front();
        frontier.pop();
        stats.cellsExplored++;

        if (current.row == goal.row && current.col == goal.col) {
            stats.found = true;
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nr = current.row + DR[d];
            int nc = current.col + DC[d];
            if (grid[nr][nc] != WALL && !visited[nr][nc]) {
                visited[nr][nc] = true;
                parent[nr][nc] = current;
                frontier.push({nr, nc});
            }
        }
    }

    if (!stats.found) {
        return stats;
    }

    // Walk backwards from the goal using the parent links.
    vector<Point> path;
    Point step = goal;
    while (!(step.row == start.row && step.col == start.col)) {
        path.push_back(step);
        step = parent[step.row][step.col];
    }
    reverse(path.begin(), path.end());   // now it runs start -> goal
    stats.pathLength = (int)path.size();

    // Draw the path one dot at a time (or all at once if not animating).
    for (const Point& p : path) {
        if (!(p.row == goal.row && p.col == goal.col)) {
            grid[p.row][p.col] = PATH;
        }
        if (animate) {
            clearScreen();
            print(false);
            pause(20);
        }
    }

    return stats;
}

void Maze::clearPath() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (grid[r][c] == PATH) {
                grid[r][c] = OPEN;
            }
        }
    }
}

void Maze::print(bool showPlayer) const {
    for (int r = 0; r < rows; r++) {
        string line;
        for (int c = 0; c < cols; c++) {
            char ch = grid[r][c];
            if (showPlayer && r == player.row && c == player.col) {
                ch = PLAYER;
            } else if (r == start.row && c == start.col) {
                ch = START;
            } else if (r == goal.row && c == goal.col) {
                ch = GOAL;
            }
            // Print each character twice so the maze looks square
            // (terminal characters are about twice as tall as they are wide).
            line += ch;
            line += (ch == WALL) ? WALL : ' ';
        }
        cout << line << '\n';
    }
}

bool Maze::movePlayer(char direction) {
    int d;
    switch (direction) {
        case 'w': case 'W': d = 0; break;   // up
        case 'd': case 'D': d = 1; break;   // right
        case 's': case 'S': d = 2; break;   // down
        case 'a': case 'A': d = 3; break;   // left
        default: return false;
    }

    int nr = player.row + DR[d];
    int nc = player.col + DC[d];
    if (grid[nr][nc] == WALL) {
        return false;   // bumped into a wall
    }
    player = {nr, nc};
    return true;
}

void Maze::resetPlayer() {
    player = start;
}

bool Maze::playerAtGoal() const {
    return player.row == goal.row && player.col == goal.col;
}

bool Maze::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) {
        return false;
    }
    out << "Maze " << width << "x" << height << " (seed " << seed << ")\n";
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            char ch = grid[r][c];
            if (r == start.row && c == start.col) ch = START;
            else if (r == goal.row && c == goal.col) ch = GOAL;
            out << ch << ((ch == WALL) ? WALL : ' ');
        }
        out << '\n';
    }
    return true;
}
