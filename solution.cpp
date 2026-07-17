#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
private:
    // Directions to move: Down (D), Left (L), Right (R), Up (U)
    // Order is strictly alphabetical: 'D', 'L', 'R', 'U' to guarantee lexicographical sorting
    const int dr[4] = {1, 0, 0, -1};
    const int dc[4] = {0, -1, 1, 0};
    const char dir[4] = {'D', 'L', 'R', 'U'};

    void solve(int r, int c, vector<vector<int>>& m, int n, string& path, 
               vector<vector<bool>>& visited, vector<string>& result) {
        // Base case: Reached the destination cell (N-1, N-1)
        if (r == n - 1 && c == n - 1) {
            result.push_back(path);
            return;
        }

        // Explore all 4 directions in lexicographical order
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            // Check if the next cell is valid, open (1), and not yet visited
            if (nr >= 0 && nr < n && nc >= 0 && nc < n && m[nr][nc] == 1 && !visited[nr][nc]) {
                visited[nr][nc] = true;
                path.push_back(dir[i]);
                
                // Recursively explore this path
                solve(nr, nc, m, n, path, visited, result);
                
                // Backtrack: undo the choice
                path.pop_back();
                visited[nr][nc] = false;
            }
        }
    }

public:
    vector<string> findPath(vector<vector<int>>& m, int n) {
        vector<string> result;
        // Edge case: if start or end is blocked, no path can exist
        if (n == 0 || m[0][0] == 0 || m[n - 1][n - 1] == 0) {
            return result;
        }
        
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        string path = "";
        
        // Mark the starting position as visited
        visited[0][0] = true;
        solve(0, 0, m, n, path, visited, result);
        
        return result;
    }
};

int main() {
    // Optimizing input/output operations for competitive programming
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (cin >> t) {
        while (t--) {
            int n;
            cin >> n;
            vector<vector<int>> m(n, vector<int>(n));
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    cin >> m[i][j];
                }
            }
            Solution obj;
            vector<string> result = obj.findPath(m, n);
            
            if (result.empty()) {
                cout << -1 << "\n";
            } else {
                for (size_t i = 0; i < result.size(); i++) {
                    cout << result[i] << (i + 1 == result.size() ? "" : " ");
                }
                cout << "\n";
            }
        }
    }
    return 0;
}
