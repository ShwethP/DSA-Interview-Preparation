# Recursion Q10 – Check if an Array Is Sorted

## Problem
Check whether an array is sorted in non-decreasing (ascending) order using recursion.

## C++ Solution

```cpp
bool isSorted(vector<int> &a, int i)
{
    if (i >= a.size() - 1)
        return true;

    if (a[i] > a[i + 1])
        return false;

    return isSorted(a, i + 1);
}
```

## Logic

1. Start at index 0.
2. Compare the current element with the next element.
3. If `a[i] > a[i + 1]`, the array is not sorted. Return false.
4. Otherwise, recursively check the next index.
5. When the last element is reached, return true because every adjacent pair has been checked.

## Dry Run

Input: `{1, 2, 3, 4}`

- `isSorted(a, 0)`: 1 <= 2, continue.
- `isSorted(a, 1)`: 2 <= 3, continue.
- `isSorted(a, 2)`: 3 <= 4, continue.
- `isSorted(a, 3)`: Base condition, return true.

Output: `true`

Unsorted example: `{1, 3, 2, 4}`

At index 1, `3 > 2`, so return false immediately.

## Complexity

- Time: O(N)
- Auxiliary Space: O(N) due to recursion stack.

## Key Learning

- Process an array one index at a time.
- Compare adjacent elements.
- Return early when a condition fails.
- The base condition is reached after all adjacent pairs have been checked.

For an empty array or a single-element array, the result is also true. Handle arrays with fewer than two elements before starting this recursive function.