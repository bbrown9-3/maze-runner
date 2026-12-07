// maze.h
// Declares the Maze class: a grid-based maze that can generate itself,
// solve itself, and let a human player walk through it.

#ifndef MAZE_H
#define MAZE_H

#include <string>
#include <vector>

// Characters used to draw the maze in the terminal.
const char WALL   = '#';
const char OPEN   = ' ';
const char PATH   = '.';   // shortest path found by the solver
const char PLAYER = '@';
const char START  = 'S';
const char GOAL   = 'G';

// A simple (row, column) position in the grid.
struct Point {
    int row;
    int col;
};

// Statistics collected by the solver so we can show them to the user.
struct SolveStats {
    bool found;          // did BFS reach the goal?
    int pathLength;      // number of steps on the shortest path
    int cellsExplored;   // how many cells BFS looked at before finishing
};

class Maze {
public:
    // Builds a maze with the given number of "rooms" across and down.
    // The actual character grid is (2*height + 1) by (2*width + 1)
    // because walls sit between rooms.
    Maze(int width, int height, unsigned int seed);

    // Carves passages with the "recursive backtracker" algorithm
    // (implemented with an explicit stack instead of recursion).
    // If animate is true, the maze is redrawn as it is carved.
    void generate(bool animate);

    // Finds the shortest path from start to goal using breadth-first search
    // and marks it on the grid with PATH characters.
    SolveStats solve(bool animate);

    // Removes any solution dots so the maze can be played or solved again.
    void clearPath();

    // Prints the maze. If showPlayer is true, the player is drawn too.
    void print(bool showPlayer) const;

    // Tries to move the player one square. Returns true if the move worked.
    bool movePlayer(char direction);

    // Puts the player back at the start square.
    void resetPlayer();

    // True when the player is standing on the goal.
    bool playerAtGoal() const;

    // Writes the maze to a text file. Returns true on success.
    bool saveToFile(const std::string& filename) const;

    int getWidth() const  { return width; }
    int getHeight() const { return height; }

private:
    int width;              // rooms across
    int height;             // rooms down
    int rows;               // grid rows    = 2*height + 1
    int cols;               // grid columns = 2*width  + 1
    unsigned int seed;      // random seed, so a maze can be recreated
    std::vector<std::vector<char>> grid;
    Point start;
    Point goal;
    Point player;

    bool inBounds(int r, int c) const;
    void pause(int milliseconds) const;
    void clearScreen() const;
};

#endif
