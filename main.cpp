// main.cpp
// Maze Runner: generate a random maze, try to solve it yourself,
// then watch the computer find the shortest path.

#include "maze.h"

#include <ctime>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// Reads a whole number from the user between low and high (inclusive).
// Keeps asking until the input is valid.
int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            exit(0);   // input stream closed (e.g. Ctrl+D): just quit
        }
        cout << "  Please enter a number from " << low << " to " << high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Asks a yes/no question. Returns true for yes.
bool readYesNo(const string& prompt) {
    string answer;
    while (true) {
        cout << prompt << " (y/n): ";
        if (!getline(cin, answer)) {
            exit(0);
        }
        if (answer == "y" || answer == "Y") return true;
        if (answer == "n" || answer == "N") return false;
        cout << "  Please type y or n.\n";
    }
}

void printMenu() {
    cout << "\n========== MAZE RUNNER ==========\n";
    cout << " 1. Generate a new maze\n";
    cout << " 2. Show the current maze\n";
    cout << " 3. Play the maze yourself\n";
    cout << " 4. Let the computer solve it\n";
    cout << " 5. Save the maze to a file\n";
    cout << " 6. Quit\n";
    cout << "=================================\n";
}

// Builds a brand-new maze based on the user's choices.
// Returns a pointer to the new maze (the caller deletes the old one).
Maze* createMaze() {
    int width = readInt("Maze width in rooms (5-35): ", 5, 35);
    int height = readInt("Maze height in rooms (5-20): ", 5, 20);

    unsigned int seed;
    if (readYesNo("Use a specific seed so you can recreate this maze?")) {
        seed = (unsigned int)readInt("Seed (0-999999): ", 0, 999999);
    } else {
        seed = (unsigned int)time(nullptr) % 1000000;
    }

    bool animate = readYesNo("Animate the generation?");

    Maze* maze = new Maze(width, height, seed);
    maze->generate(animate);

    cout << "\nGenerated a " << width << " x " << height
         << " maze (seed " << seed << ").\n\n";
    maze->print(false);
    return maze;
}

// Lets the player walk through the maze with W/A/S/D.
// Several moves can be typed at once, e.g. "ddsss" then Enter.
// Returns the number of successful moves, or -1 if the player gave up.
int playMaze(Maze& maze) {
    maze.clearPath();
    maze.resetPlayer();

    int moves = 0;
    int bumps = 0;
    string input;

    cout << "\nYou are the @. Reach the G!\n";
    cout << "Type moves with W (up), A (left), S (down), D (right).\n";
    cout << "You can type several at once, like \"ddss\", then press Enter.\n";
    cout << "Type q to give up.\n\n";

    while (!maze.playerAtGoal()) {
        maze.print(true);
        cout << "Moves: " << moves << "   Wall bumps: " << bumps << "\n> ";
        if (!getline(cin, input)) {
            return -1;
        }

        for (char ch : input) {
            if (ch == 'q' || ch == 'Q') {
                cout << "You gave up after " << moves << " moves.\n";
                return -1;
            }
            if (maze.movePlayer(ch)) {
                moves++;
                if (maze.playerAtGoal()) {
                    break;   // ignore any extra keys once we've won
                }
            } else if (ch != ' ') {
                bumps++;
            }
        }
    }

    maze.print(true);
    cout << "\nYou escaped in " << moves << " moves (" << bumps
         << " wall bumps)!\n";
    return moves;
}

// Runs the BFS solver and reports how it compares with the player.
void computerSolve(Maze& maze, int playerMoves) {
    bool animate = readYesNo("Animate the solution?");
    SolveStats stats = maze.solve(animate);

    if (!animate) {
        maze.print(false);
    }

    if (!stats.found) {
        cout << "\nNo path found. (This should never happen in a perfect maze!)\n";
        return;
    }

    cout << "\nShortest path: " << stats.pathLength << " steps.\n";
    cout << "BFS explored " << stats.cellsExplored << " squares to find it.\n";

    if (playerMoves > 0) {
        int extra = playerMoves - stats.pathLength;
        if (extra == 0) {
            cout << "You found the shortest path. Perfect run!\n";
        } else {
            double efficiency = 100.0 * stats.pathLength / playerMoves;
            cout << "You took " << extra << " extra steps ("
                 << (int)efficiency << "% efficient).\n";
        }
    }
}

int main() {
    cout << "Welcome to MAZE RUNNER!\n";
    cout << "Generate a random maze, try to escape it, then watch the\n";
    cout << "computer find the shortest way out.\n";

    Maze* maze = nullptr;
    int lastPlayerMoves = 0;   // remembered so we can compare with the solver
    bool running = true;

    while (running) {
        printMenu();
        int choice = readInt("Choose an option: ", 1, 6);

        // Options 2-5 need a maze to exist first.
        if (choice >= 2 && choice <= 5 && maze == nullptr) {
            cout << "\nGenerate a maze first (option 1).\n";
            continue;
        }

        switch (choice) {
            case 1:
                delete maze;   // free the old maze (deleting nullptr is safe)
                maze = createMaze();
                lastPlayerMoves = 0;
                break;
            case 2:
                cout << '\n';
                maze->print(false);
                break;
            case 3:
                lastPlayerMoves = playMaze(*maze);
                break;
            case 4:
                computerSolve(*maze, lastPlayerMoves);
                break;
            case 5: {
                cout << "File name (e.g. maze.txt): ";
                string filename;
                getline(cin, filename);
                if (filename.empty()) filename = "maze.txt";
                if (maze->saveToFile(filename)) {
                    cout << "Saved to " << filename << ".\n";
                } else {
                    cout << "Could not write to " << filename << ".\n";
                }
                break;
            }
            case 6:
                running = false;
                break;
        }
    }

    delete maze;
    cout << "Thanks for playing!\n";
    return 0;
}
