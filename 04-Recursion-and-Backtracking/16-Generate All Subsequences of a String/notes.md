# Recursion Q16 – Generate All Subsequences of a String

## Problem
Print all possible subsequences of a given string using recursion.

A subsequence is formed by selecting or skipping characters while maintaining their original order.

Example:

Input: `"abc"`

Output:
```text
abc
ab
ac
a
bc
b
c

```

The empty line represents the empty subsequence.

## C++ Solution

```cpp
#include <bits/stdc++.h>
using namespace std;

void printSubsequences(string &s, int index, string current)
{
    // Base condition
    if (index == s.length())
    {
        cout << current << endl;
        return;
    }

    // Include current character
    printSubsequences(s, index + 1, current + s[index]);

    // Exclude current character
    printSubsequences(s, index + 1, current);
}

int main()
{
    string a = "abc";
    printSubsequences(a, 0, "");

    return 0;
}
```

## Logic

For every character, we have two choices:

1. Include the current character in the subsequence.
2. Exclude the current character from the subsequence.

After making either choice, recursively process the next character.

When `index == s.length()`, all characters have been considered. Print the current subsequence and return.

## Dry Run

Input: `"abc"`

Starting call:
`printSubsequences(s, 0, "")`

The recursion explores:

- Include a, include b, include c → `abc`
- Include a, include b, exclude c → `ab`
- Include a, exclude b, include c → `ac`
- Include a, exclude b, exclude c → `a`
- Exclude a, include b, include c → `bc`
- Exclude a, include b, exclude c → `b`
- Exclude a, exclude b, include c → `c`
- Exclude a, exclude b, exclude c → empty string

Total subsequences = 8.

## Complexity

Let N be the length of the string.

- Time: O(N × 2^N), including constructing and printing subsequences.
- Auxiliary Space: O(N²) worst case for this implementation because each recursive call holds a copied string. Recursion depth is O(N).

## Key Learning

1. Every character has two choices: include or exclude.
2. Two recursive calls represent these two choices.
3. No loop is required.
4. `current` is passed by value, so each recursive call gets its own copy.
5. Total subsequences of a string of length N = 2^N.

This include/exclude pattern is fundamental to recursion and backtracking.