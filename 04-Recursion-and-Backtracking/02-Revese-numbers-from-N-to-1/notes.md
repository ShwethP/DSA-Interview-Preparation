# Recursion Q02 – Print N to 1

### Problem
Print numbers from N to 1 in decreasing order using recursion without loops.

### Code
```cpp
void printNto1(int n)
{
    if (n < 1)
        return;

    cout << n << endl;
    printNto1(n - 1);
}
```

### Example
Input: `N = 5`

Output:
```text
5
4
3
2
1
```

### Explanation
- `n` represents the current number.
- Base condition: `n < 1`.
- Print the current number.
- Recursively call with `n - 1`.

### Complexity
- Time: O(N)
- Auxiliary Space: O(N), due to recursion stack.

### Key Learning
To print in decreasing order, print the current number before making the recursive call and decrease the parameter by 1.