# Recursion Q03 – Print 1 to N Using Backtracking

### Problem
Print numbers from 1 to N using recursion, but print only after the recursive call returns.

### Code
```cpp
void print1toN(int n)
{
    if (n == 0)
        return;

    print1toN(n - 1);
    cout << n << " ";
}
```

### Example
Input: `N = 5`

Output:
```text
1
2
3
4
5
```

### Explanation
1. Recursive calls continue until `i > n`.
2. No printing occurs while going deeper.
3. When the base condition is reached, calls start returning.
4. Each returning function prints its own value.

### Complexity
- Time: O(N)
- Auxiliary Space: O(N)

### Key Learning
Statements before a recursive call execute while going deeper. Statements after a recursive call execute while returning.

This demonstrates the backtracking phase of recursion.