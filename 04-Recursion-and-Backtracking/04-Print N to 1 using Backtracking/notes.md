# Recursion Q04 – Print N to 1 Using Backtracking

### Problem
Print numbers from N to 1 using recursion, printing after the recursive call returns.

### Code
```cpp
void printNto1(int i, int n)
{
    if (i > n)
        return;

    printNto1(i + 1, n);
    cout << i << " ";
}
```

### Function call
```cpp
printNto1(1, 5);
```

### Output
```text
5 4 3 2 1
```

### Explanation
1. Start with `i = 1`.
2. Keep calling recursively with `i + 1`.
3. Stop when `i > n`.
4. Print `i` while returning from recursive calls.

### Complexity
- Time: O(N)
- Auxiliary Space: O(N)

### Key Learning
Printing before recursion executes while going deeper. Printing after recursion executes while returning, reversing the printing order.