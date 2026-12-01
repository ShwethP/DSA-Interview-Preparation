# Recursion Q01 – Print 1 to N

### Problem
Print numbers from 1 to N in increasing order using recursion without loops.

### Code
```cpp
void print1toN(int i, int n)
{
    if (i > n)
        return;

    cout << i << endl;
    print1toN(i + 1, n);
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
- `i` is the current number.
- Base condition: `i > n`.
- Print the current number.
- Recursively call the function with `i + 1`.

### Complexity
- Time: O(N)
- Auxiliary Space: O(N), due to the recursion stack.

### Key Learning
Every recursive function needs a stopping condition. Without it, recursion will continue indefinitely until stack overflow.