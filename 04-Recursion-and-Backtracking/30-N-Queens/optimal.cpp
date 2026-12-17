
#include <iostream>
#include <vector>
using namespace std;

// Check whether placing a queen at (row, col) is safe
bool isSafe(int row, int col, vector<string> &board, int n)
{

    // Check the same column above
    for (int i = 0; i < row; i++)
    {
        if (board[i][col] == 'Q')
        {
            return false;
        }
    }

    // Check upper-left diagonal
    int i = row - 1;
    int j = col - 1;

    while (i >= 0 && j >= 0)
    {
        if (board[i][j] == 'Q')
        {
            return false;
        }

        i--;
        j--;
    }

    // Check upper-right diagonal
    i = row - 1;
    j = col + 1;

    while (i >= 0 && j < n)
    {
        if (board[i][j] == 'Q')
        {
            return false;
        }

        i--;
        j++;
    }

    return true;
}

void solve(
    int row,
    vector<string> &board,
    vector<vector<string>> &result,
    int n)
{
    // Base condition: all queens are placed
    if (row == n)
    {
        result.push_back(board);
        return;
    }

    // Try every column in the current row
    for (int col = 0; col < n; col++)
    {

        // Check whether the position is safe
        if (isSafe(row, col, board, n))
        {

            // Choose: place the queen
            board[row][col] = 'Q';

            // Recursive call for the next row
            solve(row + 1, board, result, n);

            // Backtrack: remove the queen
            board[row][col] = '.';
        }
    }
}

int main()
{

    int n = 4;

    // Create an empty chessboard
    vector<string> board(n, string(n, '.'));

    vector<vector<string>> result;

    // Start placing queens from row 0
    solve(0, board, result, n);

    // Print all solutions
    cout << "N-Queens solutions:\n\n";

    for (int i = 0; i < result.size(); i++)
    {

        cout << "Solution " << i + 1 << ":\n";

        for (string row : result[i])
        {
            cout << row << endl;
        }

        cout << endl;
    }

    cout << "Total solutions: " << result.size() << endl;

    return 0;
}
