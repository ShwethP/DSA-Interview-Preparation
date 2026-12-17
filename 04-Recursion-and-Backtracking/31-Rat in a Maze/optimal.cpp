
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

void solve(
    int row,
    int col,
    vector<vector<int>> &maze,
    vector<vector<int>> &visited,
    string &path,
    vector<string> &result,
    int n)
{
    // Base condition: destination reached
    if (row == n - 1 && col == n - 1)
    {
        result.push_back(path);
        return;
    }

    // Mark current cell as visited
    visited[row][col] = 1;

    // Direction arrays: Down, Left, Right, Up
    int dr[] = {1, 0, 0, -1};
    int dc[] = {0, -1, 1, 0};

    char direction[] = {'D', 'L', 'R', 'U'};

    // Try all four directions
    for (int i = 0; i < 4; i++)
    {

        int nextRow = row + dr[i];
        int nextCol = col + dc[i];

        // Check boundaries, open cell and visited status
        if (nextRow >= 0 && nextRow < n &&
            nextCol >= 0 && nextCol < n &&
            maze[nextRow][nextCol] == 1 &&
            visited[nextRow][nextCol] == 0)
        {

            // Choose direction
            path.push_back(direction[i]);

            // Recursive call
            solve(
                nextRow,
                nextCol,
                maze,
                visited,
                path,
                result,
                n);

            // Backtrack
            path.pop_back();
        }
    }

    // Unmark current cell
    visited[row][col] = 0;
}

int main()
{

    vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}};

    int n = maze.size();

    vector<vector<int>> visited(
        n, vector<int>(n, 0));

    string path;
    vector<string> result;

    // Check whether starting cell is blocked
    if (maze[0][0] == 1)
    {
        solve(0, 0, maze, visited, path, result, n);
    }

    // Sort paths for consistent output
    sort(result.begin(), result.end());

    cout << "All valid paths:\n";

    for (string p : result)
    {
        cout << p << endl;
    }

    cout << "\nTotal paths: " << result.size() << endl;

    return 0;
}
