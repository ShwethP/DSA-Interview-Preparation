# Recursion Q09 – Fibonacci Number

## Problem
Find the Nth Fibonacci number (0-indexed).

Fibonacci sequence:

`0, 1, 1, 2, 3, 5, 8, 13, 21, ...`

## Recursive relationship

- F(0) = 0
- F(1) = 1
- F(N) = F(N-1) + F(N-2)

## C++ Solution

```cpp
int fibonacci(int n)
{
    if (n == 0)
        return 0;

    if (n == 1)
        return 1;

    return fibonacci(n - 1) + fibonacci(n - 2);
}
```

## Dry Run: fibonacci(5)

```text
F(5)
├── F(4)
│   ├── F(3)
│   │   ├── F(2)
│   │   └── F(1)
│   └── F(2)
└── F(3)
    ├── F(2)
    └── F(1)
```

Results:
- F(0) = 0
- F(1) = 1
- F(2) = 1
- F(3) = 2
- F(4) = 3
- F(5) = 5

## Complexity

- Time: O(2^N) — exponential due to repeated calculations makes it inefficient.
- Auxiliary Space: O(N) — recursion stack depth.

## Key Learning

1. Fibonacci recursion has two recursive calls.
2. Both base conditions are necessary.
3. Repeated calculations are called overlapping subproblems.
4. Dynamic Programming can optimize this later using memoization or tabulation.