#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// Terminal formatting ANSI escape codes
const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string RED = "\033[1;31m";
const string GREEN = "\033[1;32m";
const string YELLOW = "\033[1;33m";
const string BLUE = "\033[1;34m";
const string CYAN = "\033[1;36m";
const string CLEAR_SCREEN = "\033[2J\033[H";

// Direction arrays in alphabetical order: D, L, R, U
const int dr[4] = {1, 0, 0, -1};
const int dc[4] = {0, -1, 1, 0};
const char dir[4] = {'D', 'L', 'R', 'U'};

// Global step counter for visualization metrics
int totalSteps = 0;

void printMaze(const vector<vector<int>>& maze, int n, int ratR, int ratC, const string& currentPath, int speedMs) {
    // Move cursor to top-left to avoid screen flickering
    cout << "\033[H";
    
    cout << BOLD << CYAN << "==================================================\n";
    cout << "          RAT IN A MAZE BACKTRACKING SIMULATOR    \n";
    cout << "==================================================\n" << RESET;
    
    cout << "\nLegend:  " 
         << RED << "# Wall   " << RESET 
         << CYAN << ". Open   " << RESET 
         << GREEN << "* Active Path   " << RESET 
         << BLUE << "x Backtracked/Visited   " << RESET 
         << YELLOW << "🐀/R Rat" << RESET << "\n\n";

    for (int r = 0; r < n; ++r) {
        cout << "  ";
        for (int c = 0; c < n; ++c) {
            if (r == ratR && c == ratC) {
                cout << YELLOW << "R " << RESET; // Current Rat Position
            } else if (r == n - 1 && c == n - 1) {
                cout << GREEN << "E " << RESET; // Destination/Exit
            } else if (r == 0 && c == 0) {
                cout << GREEN << "S " << RESET; // Start
            } else if (maze[r][c] == 0) {
                cout << RED << "# " << RESET; // Wall
            } else if (maze[r][c] == 2) {
                cout << GREEN << "* " << RESET; // Active path
            } else if (maze[r][c] == 3) {
                cout << BLUE << "x " << RESET; // Dead end / Backtracked
            } else {
                cout << CYAN << ". " << RESET; // Unvisited Open Path
            }
        }
        cout << "\n";
    }
    
    cout << "\n" << BOLD << "Path taken: " << GREEN << (currentPath.empty() ? "(none)" : currentPath) << RESET << "\n";
    cout << "Steps simulated: " << YELLOW << totalSteps << RESET << "\n";
    cout << "Visualization speed: " << speedMs << " ms/step\n";
    cout << BOLD << CYAN << "==================================================\n" << RESET;
}

void solveVisualizer(int r, int c, vector<vector<int>>& maze, int n, string& path, 
                      vector<vector<bool>>& visited, vector<string>& allPaths, int speedMs) {
    totalSteps++;
    
    // Mark current cell as active path (2)
    maze[r][c] = 2;
    printMaze(maze, n, r, c, path, speedMs);
    this_thread::sleep_for(chrono::milliseconds(speedMs));

    // Base case: Reached the exit cell (n-1, n-1)
    if (r == n - 1 && c == n - 1) {
        allPaths.push_back(path);
        cout << GREEN << BOLD << "\n🎉 SUCCESS! Path Found: " << path << RESET << "\n";
        this_thread::sleep_for(chrono::milliseconds(speedMs * 3));
    } else {
        // Try all 4 directions in lexicographical order: Down, Left, Right, Up
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < n && nc >= 0 && nc < n && maze[nr][nc] == 1 && !visited[nr][nc]) {
                visited[nr][nc] = true;
                path.push_back(dir[i]);
                
                solveVisualizer(nr, nc, maze, n, path, visited, allPaths, speedMs);
                
                // Backtrack actions
                path.pop_back();
                visited[nr][nc] = false;
            }
        }
    }

    // Backtrack: mark current cell as backtracked (3)
    maze[r][c] = 3;
    printMaze(maze, n, r, c, path, speedMs);
    this_thread::sleep_for(chrono::milliseconds(speedMs));
    
    // Restore cell to open path (1) before returning
    maze[r][c] = 1;
}

void runSimulation(vector<vector<int>>& maze, int n, int speedMs) {
    vector<string> allPaths;
    vector<vector<bool>> visited(n, vector<bool>(n, false));
    string path = "";
    totalSteps = 0;
    
    cout << CLEAR_SCREEN;
    
    if (maze[0][0] == 0 || maze[n-1][n-1] == 0) {
        cout << RED << BOLD << "Error: The starting position (0,0) or destination (" << n-1 << "," << n-1 << ") is blocked.\n" << RESET;
        this_thread::sleep_for(chrono::seconds(2));
        return;
    }
    
    visited[0][0] = true;
    solveVisualizer(0, 0, maze, n, path, visited, allPaths, speedMs);
    
    // Clear screen to print final results
    cout << CLEAR_SCREEN;
    cout << BOLD << GREEN << "=== SIMULATION COMPLETED ===\n\n" << RESET;
    cout << "Total steps taken: " << YELLOW << totalSteps << RESET << "\n";
    cout << "Total paths found: " << GREEN << allPaths.size() << RESET << "\n\n";
    
    if (!allPaths.empty()) {
        cout << "All valid paths (sorted lexicographically):\n";
        for (size_t i = 0; i < allPaths.size(); ++i) {
            cout << "  " << i + 1 << ". " << GREEN << allPaths[i] << RESET << "\n";
        }
    } else {
        cout << RED << "No paths exist from source to destination.\n" << RESET;
    }
    
    cout << "\nPress Enter to return to the main menu...";
    cin.ignore();
    cin.get();
}

int main() {
    srand(time(0));
    
    // Preset Maze 5x5
    vector<vector<int>> presetMaze = {
        {1, 0, 0, 0, 0},
        {1, 1, 0, 1, 1},
        {0, 1, 0, 0, 1},
        {1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1}
    };
    
    int speedMs = 250; // default speed
    
    while (true) {
        cout << CLEAR_SCREEN;
        cout << BOLD << CYAN << "==================================================\n";
        cout << "       RAT IN A MAZE VISUALIZER & CP SOLVER       \n";
        cout << "==================================================\n" << RESET;
        cout << "1. Run Visualizer on Preset 5x5 Maze\n";
        cout << "2. Run Visualizer on Randomly Generated Maze\n";
        cout << "3. Run Visualizer on Custom Maze\n";
        cout << "4. Configure Simulation Speed (Current: " << speedMs << "ms)\n";
        cout << "5. Exit\n";
        cout << "==================================================\n";
        cout << "Enter your choice: ";
        
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        
        if (choice == 5) {
            break;
        }
        
        if (choice == 1) {
            vector<vector<int>> maze = presetMaze;
            runSimulation(maze, 5, speedMs);
        } 
        else if (choice == 2) {
            cout << "\nEnter size of the maze (e.g., 5 to 10): ";
            int size;
            cin >> size;
            if (size < 2 || size > 25) {
                cout << RED << "Invalid size. Please enter a value between 2 and 25.\n" << RESET;
                this_thread::sleep_for(chrono::seconds(2));
                continue;
            }
            
            cout << "Enter wall density percentage (e.g., 10 to 45): ";
            int density;
            cin >> density;
            
            vector<vector<int>> maze(size, vector<int>(size, 1));
            for (int r = 0; r < size; ++r) {
                for (int c = 0; c < size; ++c) {
                    if ((r == 0 && c == 0) || (r == size - 1 && c == size - 1)) {
                        maze[r][c] = 1; // start & end must be open
                    } else {
                        maze[r][c] = (rand() % 100 < density) ? 0 : 1;
                    }
                }
            }
            runSimulation(maze, size, speedMs);
        } 
        else if (choice == 3) {
            cout << "\nEnter size of the maze (N x N): ";
            int size;
            cin >> size;
            if (size < 2 || size > 25) {
                cout << RED << "Invalid size.\n" << RESET;
                this_thread::sleep_for(chrono::seconds(2));
                continue;
            }
            
            cout << "Enter the maze cells (row by row, space-separated, 1 for open, 0 for wall):\n";
            vector<vector<int>> maze(size, vector<int>(size));
            for (int r = 0; r < size; ++r) {
                for (int c = 0; c < size; ++c) {
                    cin >> maze[r][c];
                }
            }
            runSimulation(maze, size, speedMs);
        } 
        else if (choice == 4) {
            cout << "\nChoose Simulation Speed:\n";
            cout << "1. Slow (600ms)\n";
            cout << "2. Medium (250ms)\n";
            cout << "3. Fast (100ms)\n";
            cout << "4. Custom delay in ms\n";
            cout << "Enter choice: ";
            int speedChoice;
            cin >> speedChoice;
            if (speedChoice == 1) speedMs = 600;
            else if (speedChoice == 2) speedMs = 250;
            else if (speedChoice == 3) speedMs = 100;
            else if (speedChoice == 4) {
                cout << "Enter custom delay (ms): ";
                cin >> speedMs;
            }
        }
    }
    
    cout << "\nThank you for using the Rat in a Maze Visualizer!\n";
    return 0;
}
