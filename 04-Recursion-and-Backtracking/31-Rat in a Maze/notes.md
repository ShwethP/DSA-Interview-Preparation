# Q31 – Rat in a Maze

## 1. Problem Statement

Given an N × N maze represented by a 2D matrix:

- `1` represents an open cell.
- `0` represents a blocked cell.

A rat starts at `(0,0)` and must reach `(N-1,N-1)`.

The rat can move in four directions:

- `D` – Down
- `L` – Left
- `R` – Right
- `U` – Up

Find all possible paths from the starting cell to the destination.

### Rules

1. The rat can move only into open cells.
2. The rat cannot visit the same cell more than once in a single path.
3. Return all valid paths.
4. If no path exists, return an empty result.

---

## 2. Approach – Backtracking

We use recursion to explore all possible paths.

We maintain:

- `row`, `col`: Current position of the rat.
- `maze`: Original maze.
- `visited`: Tracks cells already visited in the current path.
- `path`: Stores the directions taken so far.
- `result`: Stores all valid paths.
- `n`: Maze dimension.

### Main idea

At every cell:

1. Check whether we have reached the destination.
2. Mark the current cell as visited.
3. Try all four directions.
4. Check whether the next cell is inside the maze, open, and unvisited.
5. If valid, add the direction to the path and recursively explore.
6. Remove the direction when recursion returns.
7. Unmark the current cell after exploring all directions.

The backtracking pattern:

```cpp
visited[row][col] = 1;

path.push_back(direction[i]);

solve(nextRow, nextCol, ...);

path.pop_back();

visited[row][col] = 0;
```

---

## 3. Why do we need `visited`?

Imagine the rat moves through these cells:

```text
A → B
↑   ↓
D ← C
```

If we don't track visited cells, the rat could repeatedly move:

```text
A → B → C → D → A → B → C ...
```

This can create an infinite recursion.

Therefore, we mark a cell as visited when entering it.

```cpp
visited[row][col] = 1;
```

But we don't permanently mark it.

After exploring all possible paths from that cell, we reset it:

```cpp
visited[row][col] = 0;
```

Why?

Because another valid path might need to visit that same cell.

**Important:** A cell cannot be visited twice in the same path, but it can be visited in different paths.

---

## 4. Understanding Direction Arrays

Instead of writing four separate movement conditions, we use arrays.

```cpp
int dr[] = {1, 0, 0, -1};
int dc[] = {0, -1, 1, 0};

char direction[] = {'D', 'L', 'R', 'U'};
```

Each index represents one direction.

| Direction | dr | dc |
|---|---:|---:|
| Down | +1 | 0 |
| Left | 0 | -1 |
| Right | 0 | +1 |
| Up | -1 | 0 |

For example, if our current position is:

```cpp
row = 2;
col = 3;
```

Moving down:

```cpp
nextRow = 2 + 1 = 3;
nextCol = 3 + 0 = 3;
```

New position: `(3,3)`.

Moving left:

```cpp
nextRow = 2 + 0 = 2;
nextCol = 3 - 1 = 2;
```

New position: `(2,2)`.

This technique is widely used in grid-based problems.

---

## 5. Complete C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void solve(
    int row,
    int col,
    vector<vector<int>>& maze,
    vector<vector<int>>& visited,
    string& path,
    vector<string>& result,
    int n
)
{
    // Base condition: destination reached
    if (row == n - 1 && col == n - 1)
    {
        result.push_back(path);
        return;
    }

    // Mark current cell
    visited[row][col] = 1;

    // Down, Left, Right, Up
    int dr[] = {1, 0, 0, -1};
    int dc[] = {0, -1, 1, 0};

    char direction[] = {'D', 'L', 'R', 'U'};

    // Try all four directions
    for (int i = 0; i < 4; i++)
    {
        int nextRow = row + dr[i];
        int nextCol = col + dc[i];

        // Check boundaries, open cell and visited status
        if (
            nextRow >= 0 && nextRow < n &&
            nextCol >= 0 && nextCol < n &&
            maze[nextRow][nextCol] == 1 &&
            visited[nextRow][nextCol] == 0
        )
        {
            // Choose
            path.push_back(direction[i]);

            // Explore
            solve(
                nextRow,
                nextCol,
                maze,
                visited,
                path,
                result,
                n
            );

            // Undo
            path.pop_back();
        }
    }

    // Unmark current cell
    visited[row][col] = 0;
}

vector<string> findPath(
    vector<vector<int>>& maze,
    int n
)
{
    vector<string> result;

    // Handle empty or blocked starting/destination cells
    if (
        n == 0 ||
        maze[0][0] == 0 ||
        maze[n - 1][n - 1] == 0
    )
    {
        return result;
    }

    vector<vector<int>> visited(
        n,
        vector<int>(n, 0)
    );

    string path;

    solve(
        0,
        0,
        maze,
        visited,
        path,
        result,
        n
    );

    return result;
}

int main()
{
    vector<vector<int>> maze = {
        {1, 0, 0, 0},
        {1, 1, 0, 1},
        {1, 1, 0, 0},
        {0, 1, 1, 1}
    };

    int n = maze.size();

    vector<string> result = findPath(maze, n);

    for (string path : result)
    {
        cout << path << endl;
    }

    return 0;
}
```

---

## 6. Dry Run

Input:

```cpp
vector<vector<int>> maze = {
    {1, 0, 0, 0},
    {1, 1, 0, 1},
    {1, 1, 0, 0},
    {0, 1, 1, 1}
};
```

Starting position:

```cpp
row = 0;
col = 0;
path = "";
```

### First valid path: DDRDRR

| Step | Movement | Position | Path |
|---|---|---|---|
| 1 | Start | (0,0) | `""` |
| 2 | Down | (1,0) | `D` |
| 3 | Down | (2,0) | `DD` |
| 4 | Right | (2,1) | `DDR` |
| 5 | Down | (3,1) | `DDRD` |
| 6 | Right | (3,2) | `DDRDR` |
| 7 | Right | (3,3) | `DDRDRR` |

We reach the destination:

```cpp
if (row == n - 1 && col == n - 1)
{
    result.push_back(path);
    return;
}
```

The path is stored.

### Second valid path: DRDDRR

The algorithm backtracks and explores another possible route.

| Step | Movement | Position | Path |
|---|---|---|---|
| 1 | Start | (0,0) | `""` |
| 2 | Down | (1,0) | `D` |
| 3 | Right | (1,1) | `DR` |
| 4 | Down | (2,1) | `DRD` |
| 5 | Down | (3,1) | `DRDD` |
| 6 | Right | (3,2) | `DRDDR` |
| 7 | Right | (3,3) | `DRDDRR` |

We store this path too.

Final result:

```cpp
{
    "DDRDRR",
    "DRDDRR"
}
```

---

## 7. Complexity Analysis

Let N be the dimension of the maze.

### Time Complexity

At every cell, we can try up to four directions.

The recursion explores possible paths without revisiting cells within a path.

A conservative upper bound is:

```text
O(4^(N²))
```

This is an upper bound on the search tree; visited checks and blocked cells prune many branches.

The algorithm also copies each successful path into the result.

### Auxiliary Space Complexity

```text
O(N²)
```

- `visited` requires O(N²).
- The recursion stack can reach O(N²) in the worst case.
- The current path can contain up to O(N²) moves.

This excludes the output storage.

---

## 8. Test Cases

### Test 1 – Multiple valid paths

```cpp
{
    {1, 0, 0, 0},
    {1, 1, 0, 1},
    {1, 1, 0, 0},
    {0, 1, 1, 1}
}
```

Expected:

```cpp
{"DDRDRR", "DRDDRR"}
```

### Test 2 – No valid path

```cpp
{
    {1, 0},
    {0, 1}
}
```

Expected:

```cpp
{}
```

### Test 3 – Single open cell

```cpp
{
    {1}
}
```

Expected:

```cpp
{""}
```

The rat is already at the destination, so the path is empty.

### Test 4 – Blocked starting cell

```cpp
{
    {0, 1},
    {1, 1}
}
```

Expected:

```cpp
{}
```

### Test 5 – Blocked destination

```cpp
{
    {1, 1},
    {1, 0}
}
```

Expected:

```cpp
{}
```

### Test 6 – Simple path

```cpp
{
    {1, 1},
    {0, 1}
}
```

Expected:

```cpp
{"RD"}
```

---

## 9. Important Concepts Learned

1. **Grid recursion:** Each recursive call represents the rat's current position.
2. **Direction arrays:** Use row and column offsets to move through a grid.
3. **Visited tracking:** Prevent revisiting cells in the same path.
4. **Backtracking:** Add a direction, explore, then remove it.
5. **Boundary checking:** Never access positions outside the grid.
6. **Path construction:** Build a string representing the sequence of movements.
7. **Multiple solutions:** Store every path that reaches the destination.

### Connection to Previous Questions

- Q29 – Letter Combinations: Explore all possible choices at each recursion level.
- Q30 – N-Queens: Validate a choice before exploring further.
- Q31 – Rat in a Maze: Explore four possible directions and track visited cells.

**Key takeaway:** Grid backtracking follows the same choose → explore → undo pattern, but now the choices represent movements rather than numbers or letters.