# Recursion Q13 – Find First Occurrence

## Problem
Find the index of the first occurrence of a target element in an array using recursion.

## C++ Solution

```cpp
int firstOccurrence(vector<int> &a, int i, int target)
{
    if (i == a.size())
        return -1;

    if (a[i] == target)
        return i;

    return firstOccurrence(a, i + 1, target);
}
```

## Logic

1. Start searching from index 0.
2. If index reaches the array size, return -1 (not found).
3. If the current element matches the target, return its index.
4. Otherwise, recursively check the next index.

## Dry Run

Input: `{2, 4, 6, 4, 8}`, target = `4`

- Index 0: 2 != 4 → continue.
- Index 1: 4 == 4 → return 1.

The second occurrence is ignored because the function returns immediately after finding the first match.

## Complexity

- Time: O(N) worst case.
- Auxiliary Space: O(N) due to recursion stack.

## Key Learning

Searching from left to right and returning immediately on a match guarantees the first occurrence.