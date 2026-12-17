# Q30 – N-Queens

## 1. Problem Statement

The N-Queens problem asks us to place N queens on an N × N chessboard so that no two queens attack each other.

A queen can attack another queen if they share:
- The same row.
- The same column.
- The same diagonal.

We need to return all possible valid board arrangements.

### Example

Input:
```cpp
n = 4;
```

Output:
```cpp
{
    {
        ".Q..",
        "...Q",
        "Q...",
        "..Q."
    },
    {
        "..Q.",
        "Q...",
        "...Q",
        ".Q.."
    }
}
```

There are two valid arrangements for N = 4.

---

## 2. Approach – Backtracking

We place queens one row at a time.

We maintain:
- `row`: Current row where we need to place a queen.
- `board`: Current chessboard.
- `result`: All valid board arrangements.
- `n`: Board size.

### Main idea

For every row:

1. Try every column.
2. Check whether the position is safe.
3. If safe, place a queen.
4. Recursively process the next row.
5. Remove the queen when the recursive call returns.
6. Try the next column.

The general pattern:

```cpp
board[row][col] = 'Q';

solve(row + 1, board, result, n);

board[row][col] = '.';
```

This is backtracking: choose, explore, undo.

---

## 3. Why do we only check three directions?

Because we place exactly one queen in each row, moving from top to bottom.

When processing the current row, queens can only exist in earlier rows.

Therefore, we only need to check:

1. Same column above.
2. Upper-left diagonal.
3. Upper-right diagonal.

We don't need to check:
- The same row: Only one queen is placed per row.
- Rows below: They haven't been processed yet.

---

## 4. Complete C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

bool isSafe(
    int row,
    int col,
    vector<string>& board,
    int n
)
{
    // Check the same column above
    for (int i = 0; i < row; i++)
    {
        if (board[i][col] == 'Q')
            return false;
    }

    // Check upper-left diagonal
    int i = row - 1;
    int j = col - 1;

    while (i >= 0 && j >= 0)
    {
        if (board[i][j] == 'Q')
            return false;

        i--;
        j--;
    }

    // Check upper-right diagonal
    i = row - 1;
    j = col + 1;

    while (i >= 0 && j < n)
    {
        if (board[i][j] == 'Q')
            return false;

        i--;
        j++;
    }

    return true;
}

void solve(
    int row,
    vector<string>& board,
    vector<vector<string>>& result,
    int n
)
{
    // Base condition: all queens placed
    if (row == n)
    {
        result.push_back(board);
        return;
    }

    // Try every column in the current row
    for (int col = 0; col < n; col++)
    {
        if (isSafe(row, col, board, n))
        {
            // Choose
            board[row][col] = 'Q';

            // Explore
            solve(row + 1, board, result, n);

            // Undo
            board[row][col] = '.';
        }
    }
}

vector<vector<string>> solveNQueens(int n)
{
    vector<vector<string>> result;

    vector<string> board(
        n,
        string(n, '.')
    );

    solve(0, board, result, n);

    return result;
}

int main()
{
    int n = 4;

    vector<vector<string>> result = solveNQueens(n);

    for (const auto& board : result)
    {
        for (const string& row : board)
        {
            cout << row << endl;
        }

        cout << endl;
    }

    return 0;
}
```

---

## 5. Understanding the base condition

```cpp
if (row == n)
{
    result.push_back(board);
    return;
}
```

For a board of size 4:

- Row 0: Place first queen.
- Row 1: Place second queen.
- Row 2: Place third queen.
- Row 3: Place fourth queen.
- Row 4: All four queens have been placed.

Therefore, `row == n` means we have successfully constructed a valid arrangement.

We store a copy of the board and return.

If we reach a row where no column is safe, the loop finishes without making a recursive call. The function returns, and the previous row gets another opportunity to try a different column.

---

## 6. Dry Run – N = 4

One valid path:

| Step | Row | Column | Current placement |
|---|---:|---:|---|
| 1 | 0 | 1 | `.Q..` |
| 2 | 1 | 3 | `...Q` |
| 3 | 2 | 0 | `Q...` |
| 4 | 3 | 2 | `..Q.` |

Now:

```cpp
row == 4
n == 4
```

The base condition is reached.

The board is stored:

```cpp
{
    ".Q..",
    "...Q",
    "Q...",
    "..Q."
}
```

After returning:
- The queen at row 3, column 2 is removed.
- The previous recursive call continues its loop.
- Other possible columns are explored.
- Eventually, the queen at row 2 is also removed.
- The algorithm tries other placements.

This continues until every possible arrangement has been explored.

---

## 7. Complexity Analysis

Let N be the size of the board.

### Time Complexity

At each row, we try up to N columns.

However, because we place at most one queen in each row and cannot reuse a column, the number of possible placement paths is bounded by the permutations of N columns.

The search is bounded by O(N!).

Each safety check takes O(N) time because it scans the column and diagonals.

Therefore, a useful upper bound is:

```text
O(N × N!)
```

This is an upper-bound analysis; safety checks and pruning mean not every possible permutation reaches a complete board.

### Auxiliary Space Complexity

```text
O(N²)
```

The board requires N × N space.

The recursion stack has depth at most N, and the additional row/column variables use constant space per call.

This excludes the output storage.

---

## 8. Test Cases

| # | N | Expected number of solutions |
|---|---:|---:|
| 1 | 1 | 1 |
| 2 | 2 | 0 |
| 3 | 3 | 0 |
| 4 | 4 | 2 |
| 5 | 5 | 10 |
| 6 | 6 | 4 |

For N = 1, the only board is:

```cpp
{"Q"}
```

For N = 2 and N = 3, no valid arrangement exists.

---

## 9. Important Concepts Learned

1. **Row-by-row recursion:** Each recursive level handles one row.
2. **Safety checking:** A queen cannot share a column or diagonal with an existing queen.
3. **Pruning:** Unsafe positions are discarded immediately.
4. **Backtracking:** Place a queen, explore further, then remove it.
5. **Base condition:** Reaching row N means all queens were successfully placed.
6. **Result storage:** Store a copy of the board because the original board is modified during backtracking.

### Connection to previous questions

- Q24 – Subsets II: Loop through choices at each recursion level.
- Q28 – Combination Sum III: Choose, recurse, and undo.
- Q29 – Letter Combinations: Explore every available choice at the current level.
- Q30 – N-Queens: Explore possible placements, but only continue when a placement is valid.

**Key takeaway:** Backtracking becomes especially powerful when we combine recursive exploration with a validity check that prunes impossible choices early.