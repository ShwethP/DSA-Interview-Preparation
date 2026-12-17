
#include <iostream>
#include <vector>
#include <string>
using namespace std;

bool searchWord(
    int row,
    int col,
    int index,
    vector<vector<char>> &board,
    string &word,
    vector<vector<bool>> &visited)
{
    // Base condition: all characters matched
    if (index == word.size())
    {
        return true;
    }

    int rows = board.size();
    int cols = board[0].size();

    // Check boundaries
    if (row < 0 || row >= rows ||
        col < 0 || col >= cols)
    {
        return false;
    }

    // Check character and visited status
    if (visited[row][col] ||
        board[row][col] != word[index])
    {
        return false;
    }

    // Choose: mark current cell as visited
    visited[row][col] = true;

    // Four possible directions
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    // Explore all four directions
    for (int i = 0; i < 4; i++)
    {

        int nextRow = row + dr[i];
        int nextCol = col + dc[i];

        if (searchWord(
                nextRow,
                nextCol,
                index + 1,
                board,
                word,
                visited))
        {
            // Backtrack before returning success
            visited[row][col] = false;
            return true;
        }
    }

    // Backtrack: unmark current cell
    visited[row][col] = false;

    return false;
}

bool exist(vector<vector<char>> &board, string word)
{

    int rows = board.size();
    int cols = board[0].size();

    vector<vector<bool>> visited(
        rows, vector<bool>(cols, false));

    // Try every cell as a starting point
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {

            if (searchWord(
                    row, col, 0, board, word, visited))
            {
                return true;
            }
        }
    }

    return false;
}

int main()
{

    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}};

    string word = "ABCCED";

    if (exist(board, word))
    {
        cout << "Word found!" << endl;
    }
    else
    {
        cout << "Word not found!" << endl;
    }

    return 0;
}
