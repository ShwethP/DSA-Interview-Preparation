# Recursion Q11 – Sum of Array Elements

## Problem
Find the sum of all elements in an array using recursion.

## C++ Solution

```cpp
int arraySum(vector<int> &a, int i)
{
    // Base condition
    if (i == a.size())
        return 0;

    // Recursive logic
    return a[i] + arraySum(a, i + 1);
}
```

Call the function using:

```cpp
arraySum(a, 0);
```

## Recursive Relationship

`Sum(i) = a[i] + Sum(i + 1)`

Meaning:
- Add the current element.
- Recursively calculate the sum of the remaining elements.
- Return the combined result.

## Dry Run

Input: `{10, 20, 30, 40}`

Initial call: `arraySum(a, 0)`

### Going down – recursive calls

```text
arraySum(a, 0) = 10 + arraySum(a, 1)
arraySum(a, 1) = 20 + arraySum(a, 2)
arraySum(a, 2) = 30 + arraySum(a, 3)
arraySum(a, 3) = 40 + arraySum(a, 4)
arraySum(a, 4) = 0  // Base condition
```

### Coming back – returning results

```text
arraySum(a, 4) = 0
arraySum(a, 3) = 40 + 0  = 40
arraySum(a, 2) = 30 + 40 = 70
arraySum(a, 1) = 20 + 70 = 90
arraySum(a, 0) = 10 + 90 = 100
```

Output: `100`

## Complexity

- Time: O(N)
- Auxiliary Space: O(N) due to recursion stack.

## Key Learning

1. The base condition returns 0 because adding 0 does not change the sum.
2. Each recursive call waits for the next call to return.
3. The final answer is calculated while recursion returns.
4. This pattern is called recursion with a return value.