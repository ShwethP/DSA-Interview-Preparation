# Recursion Q12 – Search an Element in an Array

## Problem
Check whether a target element exists in an array using recursion.

## C++ Solution

```cpp
bool searchElement(vector<int> &a, int i, int target)
{
    // Base condition
    if (i == a.size())
        return false;

    // Check current element
    if (a[i] == target)
        return true;

    // Recursive call
    return searchElement(a, i + 1, target);
}
```

Call:

```cpp
searchElement(a, 0, target);
```

## Logic

1. Start searching from index 0.
2. If the index reaches the array size, the target was not found. Return false.
3. If the current element equals the target, return true.
4. Otherwise, recursively search the next index.

## Dry Run

Input: `{4, 7, 2, 9, 5}`, target = `9`

```text
searchElement(a, 0, 9) → 4 != 9
searchElement(a, 1, 9) → 7 != 9
searchElement(a, 2, 9) → 2 != 9
searchElement(a, 3, 9) → 9 == 9
```

Return: `true`

If the target does not exist, recursion reaches `i == a.size()` and returns `false`.

## Complexity

- Time: O(N) worst case.
- Auxiliary Space: O(N) due to recursion stack.
- Best-case Time: O(1).

## Key Learning

This is recursive linear search.

Unlike binary search, the array does not need to be sorted.

The function returns immediately when the target is found.