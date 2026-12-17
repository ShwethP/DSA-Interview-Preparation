# Q33 – Sudoku Solver (Recursion and Backtracking)

## 1. Problem Statement

Given a 9×9 Sudoku board, fill all empty cells so that the completed board follows these rules:

1. Every row must contain digits 1–9 exactly once.
2. Every column must contain digits 1–9 exactly once.
3. Every 3×3 subgrid must contain digits 1–9 exactly once.

The empty cells are represented by `'.'`.

Solve the Sudoku by modifying the original board.

Return `true` if a solution is found and `false` if no solution exists.

## 2. Example

Input:

```text
5 3 . | . 7 . | . . .
6 . . | 1 9 5 | . . .
. 9 8 | . . . | . 6 .
------+-------+------
8 . . | . 6 . | . . 3
4 . . | 8 . 3 | . . 1
7 . . | . 2 . | . . 6
------+-------+------
. 6 . | . . . | 2 8 .
. . . | 4 1 9 | . . 5
. . . | . 8 . | . 7 9
```

One valid solution:

```text
5 3 4 | 6 7 8 | 9 1 2
6 7 2 | 1 9 5 | 3 4 8
1 9 8 | 3 4 2 | 5 6 7
------+-------+------
8 5 9 | 7 6 1 | 4 2 3
4 2 6 | 8 5 3 | 7 9 1
7 1 3 | 9 2 4 | 8 5 6
------+-------+------
9 6 1 | 5 3 7 | 2 8 4
2 8 7 | 4 1 9 | 6 3 5
3 4 5 | 2 8 6 | 1 7 9
```

## 3. Approach – Recursion and Backtracking

The idea is to solve the Sudoku one empty cell at a time.

### Step 1: Find an empty cell

Traverse the board using two loops:

```cpp
for (int row = 0; row < 9; row++)
{
    for (int col = 0; col < 9; col++)
    {
        if (board[row][col] == '.')
        {
            // We found an empty cell.
        }
    }
}
```

We only need to make a decision when we encounter an empty cell.

Already-filled cells are skipped.

### Step 2: Try digits from 1 to 9

For the empty cell, try every possible digit:

```cpp
for (char num = '1'; num <= '9'; num++)
```

Why use `char`?

Because the board stores characters, not integers.

For example:

- `'1'` is a character.
- `1` is an integer.

We use characters so that the digit can be placed directly into the board.

### Step 3: Check whether the digit is valid

Before placing a digit, verify three conditions:

1. The digit must not already exist in the same row.
2. The digit must not already exist in the same column.
3. The digit must not already exist in the same 3×3 box.

If all three conditions pass, the placement is safe.

### Step 4: Place the digit

```cpp
board[row][col] = num;
```

This is our choice.

### Step 5: Recursively solve the remaining board

```cpp
if (solveSudoku(board))
{
    return true;
}
```

The recursive call attempts to fill the remaining empty cells.

If it successfully completes the board, return `true`.

### Step 6: Backtrack if the choice fails

```cpp
board[row][col] = '.';
```

If the recursive call returns `false`, the digit we placed did not lead to a solution.

Undo that choice and try the next digit.

### Step 7: Base condition

When the traversal finishes without finding any empty cell, the board is completely filled.

```cpp
return true;
```

This means a valid solution has been found, assuming the original puzzle was valid.

## 4. Checking whether a digit is safe

```cpp
bool isSafe(
    int row,
    int col,
    char num,
    vector<vector<char>> &board)
{
    // Check row
    for (int j = 0; j < 9; j++)
    {
        if (board[row][j] == num)
            return false;
    }

    // Check column
    for (int i = 0; i < 9; i++)
    {
        if (board[i][col] == num)
            return false;
    }

    // Find the starting cell of the 3×3 box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    // Check the 3×3 box
    for (int i = startRow; i < startRow + 3; i++)
    {
        for (int j = startCol; j < startCol + 3; j++)
        {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}
```

### Understanding the 3×3 box calculation

This is an important formula:

```cpp
int startRow = (row / 3) * 3;
int startCol = (col / 3) * 3;
```

It finds the top-left position of the 3×3 box containing the current cell.

For example:

| Current cell | Starting row | Starting column |
|---|---:|---:|
| (1, 2) | 0 | 0 |
| (4, 5) | 3 | 3 |
| (7, 8) | 6 | 6 |

Why does this work?

Integer division groups row and column indices into groups of three.

For example:

- Rows 0, 1, 2 → `row / 3 = 0`
- Rows 3, 4, 5 → `row / 3 = 1`
- Rows 6, 7, 8 → `row / 3 = 2`

Multiplying by 3 gives the starting index of the group.

The nested loops then inspect all nine cells in that box.

## 5. Complete Sudoku Solver Code

```cpp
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
            return false;
    }

    // Check the entire column
    for (int i = 0; i < 9; i++)
    {
        if (board[i][col] == num)
            return false;
    }

    // Find the starting position of the 3×3 box
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    // Check the 3×3 box
    for (int i = startRow; i < startRow + 3; i++)
    {
        for (int j = startCol; j < startCol + 3; j++)
        {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}

bool solveSudoku(vector<vector<char>> &board)
{
    // Find an empty cell
    for (int row = 0; row < 9; row++)
    {
        for (int col = 0; col < 9; col++)
        {
            if (board[row][col] == '.')
            {
                // Try digits from 1 to 9
                for (char num = '1'; num <= '9'; num++)
                {
                    if (isSafe(row, col, num, board))
                    {
                        // Choose
                        board[row][col] = num;

                        // Explore
                        if (solveSudoku(board))
                            return true;

                        // Undo
                        board[row][col] = '.';
                    }
                }

                // No digit worked for this cell
                return false;
            }
        }
    }

    // No empty cells remain
    return true;
}
```

Note: This implementation assumes the initial board is a valid Sudoku puzzle and has exactly 9 rows and 9 columns. It does not separately validate conflicting pre-filled digits.

## 6. Dry Run – Understanding the recursion

Imagine the solver encounters an empty cell.

It tries digit `1`.

- `isSafe()` returns true.
- The solver places `1`.
- It calls `solveSudoku()` again.
- The next recursive call finds another empty cell.

Now imagine that later, no digit works for some empty cell.

That call returns `false`.

The previous call resumes execution immediately after:

```cpp
if (solveSudoku(board))
```

It then executes:

```cpp
board[row][col] = '.';
```

The previous choice is undone.

The loop continues and tries the next digit.

This process repeats until either:

- A complete valid board is found, or
- Every possible choice fails.

### Important recursion behaviour

| Situation | What happens |
|---|---|
| A digit is unsafe | Skip it |
| A digit is safe | Place it and recurse |
| Recursive call returns true | Return true immediately |
| Recursive call returns false | Undo the digit |
| All nine digits fail | Return false |
| No empty cells remain | Return true |

## 7. Time and Space Complexity

Let E be the number of empty cells in the initial Sudoku board.

### Time Complexity

For each empty cell, we may try up to 9 digits.

Each safety check examines:

- 9 cells in the row.
- 9 cells in the column.
- 9 cells in the 3×3 box.

That is a constant amount of work for a fixed 9×9 board.

A loose upper bound is:

**O(9^E)**

Backtracking usually eliminates many possibilities, so actual execution is often much faster than this upper bound.

### Auxiliary Space Complexity

The maximum recursion depth is at most E because each recursive call fills one additional empty cell.

Therefore:

**O(E)** auxiliary recursion space.

The board itself is modified in place, so there is no additional board-sized copy in this implementation.

## 8. Test Cases

### Test Case 1 – Standard Sudoku

Use the puzzle and solution shown at the beginning of these notes.

Expected:
- Return `true`.
- All empty cells should be filled.
- Every row, column, and 3×3 box must be valid.

### Test Case 2 – Already solved board

Input:

```text
534678912
672195348
198342567
859761423
426853791
713924856
961537284
287419635
345286179
```

Expected:
- Return `true`.
- Board remains unchanged.

### Test Case 3 – One empty cell

Input:

```text
53467891.
672195348
198342567
859761423
426853791
713924856
961537284
287419635
345286179
```

Expected:
- Return `true`.
- The empty cell becomes `'2'`.

## 9. Key Concepts to Remember

1. **Recursion:** Solve the remaining Sudoku by calling the same function again.
2. **Backtracking:** Undo a placement when it leads to an invalid path.
3. **Constraint checking:** A digit must satisfy row, column, and box rules.
4. **Success propagation:** Once a solution is found, `true` travels back through all recursive calls.
5. **Failure propagation:** If no digit works for an empty cell, return `false` to the previous decision.
6. **In-place modification:** The board itself stores our temporary and final choices.

## 10. Connection to Previous Backtracking Problems

| Problem | What we choose | How we validate |
|---|---|---|
| Combination Sum | A candidate number | Sum must not exceed target |
| Subsets | Include or exclude an element | No extra constraint |
| Permutations | An unused element | Check whether already used |
| N-Queens | A column for a queen | Check column and diagonals |
| Rat in a Maze | A direction to move | Check boundaries, walls, visited |
| Word Search | A neighbouring cell | Check character and visited |
| Sudoku Solver | A digit for an empty cell | Check row, column, and 3×3 box |

The overall backtracking structure is the same:

**Choose → Explore → Undo**

The main difference between these problems is the type of choice and the constraints used to validate that choice.