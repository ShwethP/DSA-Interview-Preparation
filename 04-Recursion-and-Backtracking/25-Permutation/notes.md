
# Q25 – Permutations

## Problem Statement

Given an array of distinct integers, return all possible permutations.

A permutation is an arrangement of all elements in a particular order.

Every element must appear exactly once in every permutation.

Example:

Input: `{1, 2, 3}`

Output:

```text
{1, 2, 3}
{1, 3, 2}
{2, 1, 3}
{2, 3, 1}
{3, 1, 2}
{3, 2, 1}
```

Total permutations = 3! = 6.

## Approach – Backtracking Using Frequency Array

We construct each permutation one position at a time.

We maintain:

- `a`: Original input array.
- `current`: Permutation being constructed.
- `frequency`: Tracks used elements.
- `result`: Stores completed permutations.

A frequency value of:
- `0` means the element is available.
- `1` means the element has already been selected.

## Complete Code

```cpp
void generatePermutations(
    vector<int>& a,
    vector<int>& current,
    vector<int>& frequency,
    vector<vector<int>>& result
)
{
    // Base condition
    if (current.size() == a.size())
    {
        result.push_back(current);
        return;
    }

    // Try every element
    for (int i = 0; i < a.size(); i++)
    {
        // Check whether the element is unused
        if (frequency[i] == 0)
        {
            // Choose the element
            current.push_back(a[i]);
            frequency[i] = 1;

            // Explore remaining positions
            generatePermutations(a, current, frequency, result);

            // Backtrack
            frequency[i] = 0;
            current.pop_back();
        }
    }
}
```

Call:

```cpp
vector<int> current;
vector<vector<int>> result;
vector<int> frequency(a.size(), 0);

generatePermutations(a, current, frequency, result);
```

## Understanding the Base Condition

```cpp
if (current.size() == a.size())
{
    result.push_back(current);
    return;
}
```

When the current permutation contains all N elements, we have completed one valid permutation.

We store it and return.

## Understanding the Loop

```cpp
for (int i = 0; i < a.size(); i++)
```

We start from index zero in every recursive call.

This is because permutations allow any unused element to appear next.

For example, after choosing `2`, we must still be able to choose `1`.

This is different from subset generation, where we move forward using `i + 1`.

## Understanding Frequency

```cpp
if (frequency[i] == 0)
```

We only choose elements that have not already been used in the current permutation.

After choosing:

```cpp
frequency[i] = 1;
```

After exploring:

```cpp
frequency[i] = 0;
```

This prevents selecting the same array position twice in one permutation.

## Understanding Backtracking

```cpp
current.push_back(a[i]);
frequency[i] = 1;

generatePermutations(a, current, frequency, result);

frequency[i] = 0;
current.pop_back();
```

The sequence is:

1. Choose an element.
2. Mark it as used.
3. Recursively explore all possibilities.
4. Mark it as unused.
5. Remove it from the current permutation.
6. Try another element.

Backtracking restores the state so other possibilities can be explored.

## Dry Run

Input: `{1, 2, 3}`

Initial state:

```text
current = {}
frequency = {0, 0, 0}
```

Choose 1:

```text
current = {1}
frequency = {1, 0, 0}
```

Choose 2:

```text
current = {1, 2}
frequency = {1, 1, 0}
```

Choose 3:

```text
current = {1, 2, 3}
frequency = {1, 1, 1}
```

Store `{1, 2, 3}`.

Then backtrack and explore `{1, 3, 2}`.

Repeat with 2 and 3 as the first elements.

Final result contains six permutations.

## Difference Between Subsets and Permutations

| Subsets | Permutations |
|---|---|
| Order doesn't matter | Order matters |
| Elements may be excluded | All elements must be used |
| Usually move forward with index | Try every unused element |
| No frequency array needed for distinct inputs | Frequency/visited array needed |
| `{1,2}` equals `{2,1}` | `{1,2}` differs from `{2,1}` |

## Complexity

For N distinct elements:

- Total permutations: N!
- Time: O(N × N!) including storing each permutation.
- Auxiliary space: O(N).
- Result space: O(N × N!).

## Test Cases

1. Input `{1,2,3}` → 6 permutations.
2. Input `{0,1}` → 2 permutations.
3. Input `{1}` → 1 permutation.
4. Input `{1,2,3,4}` → 24 permutations.
5. Input `{-1,0,1}` → 6 permutations.
6. Input `{}` → 1 empty permutation.

## Key Learnings

- A permutation uses every element exactly once.
- Order matters.
- Frequency/visited tracks which elements have been selected.
- Every recursive call tries all unused elements.
- We start the loop from zero because any unused element can be selected next.
- Backtracking restores the state after each recursive branch.
- For N distinct elements, there are N! permutations.
