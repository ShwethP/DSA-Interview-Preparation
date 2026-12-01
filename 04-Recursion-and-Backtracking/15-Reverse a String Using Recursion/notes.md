# Recursion Q15 – Reverse a String

## Problem
Reverse a string using recursion and two pointers.

## C++ Solution

```cpp
void reverseString(string &s, int left, int right)
{
    // Base condition
    if (left >= right)
        return;

    // Swap characters
    swap(s[left], s[right]);

    // Recursive call
    reverseString(s, left + 1, right - 1);
}
```

Call:

```cpp
string s = "HELLO";
reverseString(s, 0, s.length() - 1);
```

Output: `OLLEH`

## Logic

1. Start with left at index 0 and right at the last index.
2. If left >= right, stop recursion.
3. Swap the characters at left and right.
4. Move left forward and right backward.
5. Repeat recursively.

## Dry Run

Input: `HELLO`

- Swap H and O → `OELLH`
- Swap E and L → `OLLEH`
- left = 2, right = 2 → base condition reached.

Output: `OLLEH`

## Complexity

- Time: O(N), approximately N/2 swaps.
- Auxiliary Space: O(N) due to recursion stack.

## Key Learning

This uses the same two-pointer recursion pattern as reversing an array.

The swaps happen while going down the recursive calls. No additional work is required while returning.