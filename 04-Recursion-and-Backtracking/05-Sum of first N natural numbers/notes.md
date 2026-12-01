# Recursion Q05 – Sum of First N Natural Numbers

### Problem
Calculate the sum of the first N natural numbers using recursion.

### Code
```cpp
int sumOffirstN(int n)
{
    if (n == 0)
        return 0;

    return n + sumOffirstN(n - 1);
}
```

### Example
Input: `N = 5`

Output: `15`

Explanation:
`1 + 2 + 3 + 4 + 5 = 15`

### Recursive Relation
`Sum(N) = N + Sum(N - 1)`

### Base Condition
`if (n == 0) return 0;`

The sum of zero natural numbers is zero.

### Dry Run
```text
sum(5) = 5 + sum(4)
       = 5 + 4 + sum(3)
       = 5 + 4 + 3 + sum(2)
       = 5 + 4 + 3 + 2 + sum(1)
       = 5 + 4 + 3 + 2 + 1 + sum(0)
       = 15
```

### Complexity
- Time: O(N)
- Auxiliary Space: O(N)

### Key Learning
Use `return` when a recursive function needs to calculate and pass a result back to its caller.