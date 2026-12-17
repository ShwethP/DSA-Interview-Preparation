
#include <iostream>
#include <vector>
using namespace std;

// Check whether placing num at (row, col) is valid
bool isSafe(
    int row,
    int col,
    char num,
    vector<vector<char>> &board)
{

    // Check the entire row
    for (int j = 0; j < 9; j++)
    {
        if (board[row][j] == num)
        {
            return false;
        }
    }

    // Check the entire column
    for (int i = 0; i < 9; i++)
    {
        if (board[i][col] == num)
        {
            return false;
        }
    }

    // Find the starting position of the 3x3 box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    // Check the 3x3 box
    for (int i = startRow; i < startRow + 3; i++)
    {
        for (int j = startCol; j < startCol + 3; j++)
        {

            if (board[i][j] == num)
            {
                return false;
            }
        }
    }

    return true;
}

// Solve Sudoku using recursion and backtracking
bool solveSudoku(vector<vector<char>> &board)
{

    // Find an empty cell
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {

            if (board[row][col] == '.')
            {

                // Try numbers from 1 to 9
                for (char num = '1'; num <= '9'; num++)
                {

                    // Check whether the number is safe
                    if (isSafe(row, col, num, board))
                    {

                        // Choose: place the number
                        board[row][col] = num;

                        // Recursive call
                        if (solveSudoku(board))
                        {
                            return true;
                        }

                        // Backtrack: undo the choice
                        board[row][col] = '.';
                    }
                }

                // No number worked in this empty cell
                return false;
            }
        }
    }

    // No empty cells remain: Sudoku solved
    return true;
}

int main()
{

    vector<vector<char>> board = {
        {'5', '.', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'}};

    // Solve Sudoku
    if (solveSudoku(board))
    {

        cout << "Solved Sudoku:\n\n";

        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                cout << board[i][j] << " ";

                if ((j + 1) % 3 == 0)
                {
                    cout << "  ";
                }
            }

            cout << endl;

            if ((i + 1) % 3 == 0)
            {
                cout << endl;
            }
        }
    }
    else
    {
        cout << "No solution exists!" << endl;
    }

    return 0;
}
