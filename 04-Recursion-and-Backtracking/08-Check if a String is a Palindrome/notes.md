# Recursion Q08 – Check if a String is a Palindrome

### Problem
Check whether a string is a palindrome using recursion.

### Code
```cpp
bool isPalindrome(string &s, int left, int right)
{
    if (left >= right)
        return true;

    if (s[left] != s[right])
        return false;

    return isPalindrome(s, left + 1, right - 1);
}
```

### Examples
| Input | Output |
|---|---|
| "madam" | true |
| "racecar" | true |
| "hello" | false |
| "a" | true |
| "aa" | true |

### Approach
1. Compare the leftmost and rightmost characters.
2. If they differ, return false.
3. If they match, move both pointers inward.
4. Continue recursively.
5. If pointers meet or cross, return true.

### Base Condition
`if (left >= right) return true;`

All character pairs have matched.

### Complexity
- Time: O(N)
- Auxiliary Space: O(N), due to recursion stack.

### Key Learning
This problem applies the Two Pointer technique recursively.

The same pointer movement used in reversing an array can be reused for palindrome checking.