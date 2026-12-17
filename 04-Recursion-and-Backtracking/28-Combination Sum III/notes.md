# Q28 – Combination Sum III

## 1. Problem Statement

Given two integers `k` and `n`, find all unique combinations of exactly `k` numbers chosen from `1` to `9` whose sum equals `n`.

### Rules
- Numbers can only be selected from 1 to 9.
- Each number can be used at most once.
- Every combination must contain exactly `k` numbers.
- The order of numbers does not matter.
- Return all valid combinations without duplicates.

### Example

Input:
```cpp
k = 3;
n = 9;
```

Output:
```cpp
{
    {1, 2, 6},
    {1, 3, 5},
    {2, 3, 4}
}
```

Each combination has exactly three numbers, and each combination sums to 9.

---

## 2. Understanding the Approach

We use **Backtracking with a Loop**.

We maintain:
- `start`: The smallest number we are allowed to choose next.
- `k`: The required number of elements.
- `target`: The remaining sum we need to achieve.
- `current`: The combination currently being constructed.
- `result`: All valid combinations.

### Main idea

At every recursive call, use a loop to try numbers from `start` through `9`.

For every number `i`:

1. Choose `i` by adding it to `current`.
2. Reduce the remaining target by `i`.
3. Recursively explore the next choices, starting from `i + 1`.
4. Remove `i` from `current` when the recursive call returns.

This is the backtracking pattern:

```cpp
current.push_back(i);

combinationSum3(i + 1, k, target - i, current, result);

current.pop_back();
```

### Why `i + 1`?

Each number can be used only once.

If we choose `3`, the next recursive call starts from `4`. Therefore, `3` cannot be selected again.

Starting from `i + 1` also ensures that combinations are generated in ascending order, avoiding different orderings of the same combination.

---

## 3. Base Condition

```cpp
if (current.size() == k)
{
    if (target == 0)
    {
        result.push_back(current);
    }
    return;
}
```

There are two possibilities:

**Case 1: Exactly k numbers selected and target is zero.**

The combination is valid, so store it.

**Case 2: Exactly k numbers selected but target is not zero.**

The combination is invalid. Return without storing it.

We return in both cases because we cannot select any more numbers once we have reached the required combination size.

---

## 4. Pruning

```cpp
if (i > target)
{
    break;
}
```

The numbers are considered in ascending order.

If the current number is already greater than the remaining target, selecting it would make the sum exceed the target.

All subsequent numbers will be even larger, so there is no reason to continue the loop.

We use `break`, not `continue`, because the remaining candidates cannot work either.

---

## 5. Complete C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void combinationSum3(
    int start,
    int k,
    int target,
    vector<int>& current,
    vector<vector<int>>& result
)
{
    // Base condition
    if (current.size() == k)
    {
        if (target == 0)
        {
            result.push_back(current);
        }
        return;
    }

    // Try numbers from start to 9
    for (int i = start; i <= 9; i++)
    {
        // Pruning
        if (i > target)
        {
            break;
        }

        // Choose
        current.push_back(i);

        // Explore
        combinationSum3(
            i + 1,
            k,
            target - i,
            current,
            result
        );

        // Undo the choice
        current.pop_back();
    }
}

int main()
{
    int k = 3;
    int n = 9;

    vector<int> current;
    vector<vector<int>> result;

    combinationSum3(1, k, n, current, result);

    for (const auto& combination : result)
    {
        cout << "{ ";

        for (int num : combination)
        {
            cout << num << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}
```

---

## 6. Dry Run

Input:
```cpp
k = 3;
target = 9;
```

We start with:

```cpp
combinationSum3(1, 3, 9, {}, result);
```

### First valid path: `{1, 2, 6}`

| Step | Choice | Current | Remaining target |
|---|---:|---|---:|
| 1 | 1 | `{1}` | 8 |
| 2 | 2 | `{1,2}` | 6 |
| 3 | 6 | `{1,2,6}` | 0 |

Now:

```cpp
current.size() == k
target == 0
```

Both conditions are true, so:

```cpp
result.push_back(current);
```

We save `{1,2,6}`.

Then recursion returns and backtracking removes `6`, then `2`, then `1`.

### Second valid path: `{1, 3, 5}`

After exploring the choice `2`, the loop tries `3`.

| Step | Choice | Current | Remaining target |
|---|---:|---|---:|
| 1 | 1 | `{1}` | 8 |
| 2 | 3 | `{1,3}` | 5 |
| 3 | 5 | `{1,3,5}` | 0 |

We save `{1,3,5}`.

### Third valid path: `{2, 3, 4}`

After all paths starting with `1` have been explored, the first-level loop tries `2`.

| Step | Choice | Current | Remaining target |
|---|---:|---|---:|
| 1 | 2 | `{2}` | 7 |
| 2 | 3 | `{2,3}` | 4 |
| 3 | 4 | `{2,3,4}` | 0 |

We save `{2,3,4}`.

Final result:

```cpp
{
    {1, 2, 6},
    {1, 3, 5},
    {2, 3, 4}
}
```

---

## 7. Why do we use a loop and recursion together?

The loop explores possible choices for the current position.

The recursive call explores the remaining positions after making one choice.

For example:

```cpp
for (int i = start; i <= 9; i++)
{
    current.push_back(i);

    combinationSum3(i + 1, ...);

    current.pop_back();
}
```

Each recursive call has its own:
- `start`
- `target`
- loop variable `i`

When a deeper recursive call finishes, execution returns to the parent's loop. The parent then tries its next candidate.

This lets us explore all valid combinations.

---

## 8. Complexity Analysis

Let `N = 9`, since there are nine possible numbers.

**Time Complexity:**

The search explores combinations of numbers from 1 to 9. In the worst case, the number of subsets is bounded by:

```text
O(2^9)
```

Each valid combination is copied into the result, which takes up to `O(k)` time.

A useful upper bound including output copying is:

```text
O(2^9 * k)
```

Because the candidate set is fixed at nine numbers, the search space is small.

**Auxiliary Space Complexity:**

```text
O(k)
```

The recursion depth and the `current` combination can each grow up to `k` elements.

This excludes the space needed to store the output.

---

## 9. Test Cases

| # | k | n | Expected output |
|---|---:|---:|---|
| 1 | 3 | 7 | `{{1,2,4}}` |
| 2 | 3 | 9 | `{{1,2,6},{1,3,5},{2,3,4}}` |
| 3 | 2 | 5 | `{{1,4},{2,3}}` |
| 4 | 1 | 9 | `{{9}}` |
| 5 | 1 | 10 | `{}` |
| 6 | 9 | 45 | `{{1,2,3,4,5,6,7,8,9}}` |
| 7 | 2 | 18 | `{}` |

---

## 10. Important Concepts Learned

1. **Loop + Recursion:** The loop chooses the next possible element; recursion explores what comes after it.
2. **Backtracking:** `push_back()` makes a choice, and `pop_back()` undoes it.
3. **No Reuse:** Passing `i + 1` prevents selecting the same number again.
4. **Remaining Target:** Instead of maintaining a separate running sum, subtract each selected number from the target.
5. **Base Condition:** A combination is accepted only when it has exactly `k` elements and the remaining target is zero.
6. **Pruning:** Because candidates are sorted, `i > target` lets us stop exploring impossible choices.

### Connection to previous questions

- Q21 – Combination Sum: Reuse the same number by passing `i`.
- Q22 – Combination Sum II: Move to `i + 1` to prevent reuse.
- Q24 – Subsets II: Use a loop to generate choices at each recursion level.
- Q28 – Combination Sum III: Combine these ideas, with a fixed range of 1 to 9 and an exact combination size.

**Key pattern to remember:**

```cpp
for (int i = start; i <= limit; i++)
{
    current.push_back(i);

    recursiveCall(i + 1, ...);

    current.pop_back();
}
```

This is a reusable pattern for many combination and subset backtracking problems.