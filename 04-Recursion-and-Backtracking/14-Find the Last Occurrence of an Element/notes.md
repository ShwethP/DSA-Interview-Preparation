# Recursion Q14 – Find Last Occurrence

## Problem
Find the index of the last occurrence of a target element in an array using recursion.

## C++ Solution

```cpp
int lastOccurrence(vector<int> &a, int i, int target)
{
    if (i == a.size())
        return -1;

    // First search the remaining array
    int result = lastOccurrence(a, i + 1, target);

    // If found in the remaining array, preserve that index
    if (result != -1)
        return result;

    // Otherwise, check the current element
    if (a[i] == target)
        return i;

    return -1;
}
```

## Logic

1. Recursively search the remaining array first.
2. Store the result returned by the recursive call.
3. If the result is not -1, a later occurrence was found. Return it.
4. Otherwise, check the current element.
5. If it matches, return the current index.
6. If not, return -1.

## Dry Run

Input: `{2, 4, 6, 4, 8}`, target = `4`

Going down:
- Index 0 → Index 1 → Index 2 → Index 3 → Index 4 → Index 5
- Index 5 reaches the base condition and returns -1.

Coming back:
- Index 4: 8 is not 4 → return -1.
- Index 3: 4 matches → return 3.
- Index 2: preserve result 3.
- Index 1: preserve result 3.
- Index 0: preserve result 3.

Output: `3`

## Complexity

- Time: O(N)
- Auxiliary Space: O(N) due to recursion stack.

## Key Learning

First occurrence: Check before the recursive call.

Last occurrence: Search deeper first, then check the current element while returning.

Never put executable logic after an unconditional return statement.