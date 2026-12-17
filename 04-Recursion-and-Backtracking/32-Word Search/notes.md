# Q32 – Word Search

## 1. Problem Statement

Given:
- A 2D character board.
- A string called `word`.

Determine whether the word exists in the board.

The word must be constructed by connecting adjacent cells.

Rules:
1. You can move up, down, left, or right.
2. You cannot move diagonally.
3. You cannot use the same cell more than once in a single word path.
4. The characters must match the word in the correct order.

Return `true` if the word exists; otherwise return `false`.

### Example

Input:

```cpp
board = {
    {'A','B','C','E'},
    {'S','F','C','S'},
    {'A','D','E','E'}
};

word = "ABCCED";
```

Output:

```cpp
true
```

Explanation:

The characters can be connected in the required order using adjacent cells.

---

## 2. Approach – Backtracking

We use recursion to explore possible paths through the board.

We maintain:

- `row`, `col`: Current position.
- `index`: Current character of the word that we need to match.
- `board`: Original character matrix.
- `word`: Target word.
- `visited`: Tracks cells already used in the current path.

### Main idea

At every recursive call:

1. Check whether all characters have been matched.
2. Check whether the current position is inside the board.
3. Check whether the cell has already been visited.
4. Check whether its character matches `word[index]`.
5. Mark the current cell as visited.
6. Explore all four directions.
7. If any direction succeeds, return true.
8. Otherwise, unmark the cell and return false.

---

## 3. Base Condition

```cpp
if (index == word.size())
{
    return true;
}
```

Suppose:

```cpp
word = "CAT";
```

The recursion matches:

- Index 0: C
- Index 1: A
- Index 2: T

After matching T, we call the next recursive level with index 3.

Since:

```cpp
index == word.size()
```

All characters have been matched, so we return true.

---

## 4. Boundary and Character Checks

```cpp
if (row < 0 || row >= rows ||
    col < 0 || col >= cols)
{
    return false;
}
```

Prevents accessing positions outside the board.

```cpp
if (visited[row][col] ||
    board[row][col] != word[index])
{
    return false;
}
```

Rejects the current position if:

- The cell has already been used in this path.
- The character does not match the expected character.

---

## 5. Why do we need visited?

Imagine the word is:

```text
ABCA
```

Suppose the board allows a path from A to B to C and then back to the original A.

Without a visited matrix, the algorithm could reuse the starting cell.

But the problem explicitly says that a cell cannot be used more than once in the same path.

Therefore:

```cpp
visited[row][col] = true;
```

marks the cell as used.

After exploring:

```cpp
visited[row][col] = false;
```

This is important because another possible path may use the same cell.

The visited state belongs to the current recursive path, not to the entire search.

---

## 6. Complete C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

bool searchWord(
    int row,
    int col,
    int index,
    vector<vector<char>>& board,
    string& word,
    vector<vector<bool>>& visited
)
{
    // All characters matched
    if (index == word.size())
    {
        return true;
    }

    int rows = board.size();
    int cols = board[0].size();

    // Boundary check
    if (
        row < 0 || row >= rows ||
        col < 0 || col >= cols
    )
    {
        return false;
    }

    // Check visited and character
    if (
        visited[row][col] ||
        board[row][col] != word[index]
    )
    {
        return false;
    }

    // Choose: mark current cell
    visited[row][col] = true;

    // Up, Down, Left, Right
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    // Explore all four directions
    for (int i = 0; i < 4; i++)
    {
        int nextRow = row + dr[i];
        int nextCol = col + dc[i];

        if (
            searchWord(
                nextRow,
                nextCol,
                index + 1,
                board,
                word,
                visited
            )
        )
        {
            // Restore visited state before returning
            visited[row][col] = false;
            return true;
        }
    }

    // Backtrack
    visited[row][col] = false;

    return false;
}

bool exist(vector<vector<char>>& board, string word)
{
    if (word.empty())
        return true;

    if (board.empty() || board[0].empty())
        return false;

    int rows = board.size();
    int cols = board[0].size();

    vector<vector<bool>> visited(
        rows,
        vector<bool>(cols, false)
    );

    // Try every cell as a starting point
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            if (
                searchWord(
                    row,
                    col,
                    0,
                    board,
                    word,
                    visited
                )
            )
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
        {'A','B','C','E'},
        {'S','F','C','S'},
        {'A','D','E','E'}
    };

    string word = "ABCCED";

    cout << boolalpha << exist(board, word);

    return 0;
}
```

---

## 7. Dry Run

Input:

```cpp
word = "ABCCED";
```

One successful path:

| Step | Position | Expected character | Matched character | Index |
|---|---|---|---|---:|
| 1 | (0,0) | A | A | 0 |
| 2 | (0,1) | B | B | 1 |
| 3 | (0,2) | C | C | 2 |
| 4 | (1,2) | C | C | 3 |
| 5 | (2,2) | E | E | 4 |
| 6 | (2,1) | D | D | 5 |

After matching D:

```cpp
searchWord(..., index + 1, ...);
```

The next call has:

```cpp
index = 6;
word.size() = 6;
```

Therefore:

```cpp
return true;
```

This true value propagates back through the recursive calls.

Each successful call restores its visited cell before returning true.

---

## 8. Complexity Analysis

Let:
- R = number of rows.
- C = number of columns.
- L = length of the word.

### Time Complexity

We can start from any of the R × C cells.

From each starting cell:
- Initially, there are at most 4 possible directions.
- After the first move, we cannot immediately return to the previous cell, leaving at most 3 new directions.

Therefore:

```text
O(R × C × 4 × 3^(L-1))
```

A commonly used simplified upper bound is:

```text
O(R × C × 3^L)
```

### Auxiliary Space Complexity

```text
O(R × C + L)
```

- Visited matrix: O(R × C).
- Recursion stack: O(L), because we can match at most L characters.

This excludes the input board and word.

---

## 9. Test Cases

Use the following standard test cases.

### Test 1 – Word exists

```cpp
board = {
    {'A','B','C','E'},
    {'S','F','C','S'},
    {'A','D','E','E'}
};

word = "ABCCED";
```

Expected:

```cpp
true
```

### Test 2 – Another valid word

Same board.

```cpp
word = "SEE";
```

Expected:

```cpp
true
```

### Test 3 – Cell reuse not allowed

Same board.

```cpp
word = "ABCB";
```

Expected:

```cpp
false
```

The path would require reusing a cell.

### Test 4 – Character not present

```cpp
word = "XYZ";
```

Expected:

```cpp
false
```

### Test 5 – Single-cell board

```cpp
board = {
    {'A'}
};

word = "A";
```

Expected:

```cpp
true
```

### Test 6 – Word longer than available cells

```cpp
board = {
    {'A','B'},
    {'C','D'}
};

word = "ABCDE";
```

Expected:

```cpp
false
```

### Test 7 – Empty word

Expected:

```cpp
true
```

Under the conventional empty-string matching behavior used in this implementation.

---

## 10. Important Concepts Learned

1. **Starting from every cell:** The word can begin anywhere on the board.
2. **Index tracking:** `index` tells us which character must match next.
3. **Four-direction movement:** Explore up, down, left, and right.
4. **Visited tracking:** A cell cannot be reused in the same path.
5. **Backtracking:** Mark the cell, explore, and restore its state.
6. **Boolean propagation:** Once one valid path is found, true propagates back and stops the remaining search.

### Connection to Previous Questions

- Q30 – N-Queens: Check whether a choice is valid before exploring.
- Q31 – Rat in a Maze: Explore four directions and maintain visited cells.
- Q32 – Word Search: Use the same grid traversal, but additionally match a target string character by character.

**Key takeaway:**

In grid backtracking, the current recursive state represents your position and progress. You explore valid neighboring cells, and undo your visited state when returning.

The important difference in Word Search is that every move must also match the next character of the target word.