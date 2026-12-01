# Recursion Q06 – Factorial of N

### Problem
Calculate N! using recursion.

### Code
```cpp
long long factorial(int n)
{
    if (n <= 1)
        return 1;

    return n * factorial(n - 1);
}
```

### Examples
| Input | Output |
|---|---:|
| 5 | 120 |
| 4 | 24 |
| 3 | 6 |
| 1 | 1 |
| 0 | 1 |

### Recursive Relation
`factorial(N) = N * factorial(N - 1)`

### Base Condition
`if (n <= 1) return 1;`

Both 0! and 1! equal 1.

### Dry Run
```text
factorial(5)
= 5 * factorial(4)
= 5 * 4 * factorial(3)
= 5 * 4 * 3 * factorial(2)
= 5 * 4 * 3 * 2 * factorial(1)
= 5 * 4 * 3 * 2 * 1
= 120
```

### Complexity
- Time: O(N)
- Auxiliary Space: O(N)

### Key Learning
A recursive function can combine the result of a smaller problem using multiplication instead of addition.