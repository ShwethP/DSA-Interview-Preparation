# Q17 – Print All Subsequences Whose Sum Equals K

## Problem
Given an array and a target sum K, print all subsequences whose elements add up to K.

Example:
```cpp
arr = {1, 2, 1};
target = 2;
```

Output:
```text
1 1
2
```

## Approach – Include / Exclude

For every element, we have two choices:

1. Include the current element.
2. Exclude the current element.

Maintain:
- `index`: Current array position.
- `currentSum`: Sum of selected elements.
- `target`: Required sum.
- `current`: Current subsequence.

## C++ Solution

```cpp
void printSubsequencesWithSum(
    vector<int> &a,
    int index,
    int currentSum,
    int target,
    vector<int> &current)
{
    // Base condition
    if (index == a.size())
    {
        if (currentSum == target)
        {
            for (int num : current)
                cout << num << " ";

            cout << endl;
        }
        return;
    }

    // Include current element
    current.push_back(a[index]);

    printSubsequencesWithSum(
        a, index + 1,
        currentSum + a[index],
        target, current
    );

    // Backtrack: undo the inclusion
    current.pop_back();

    // Exclude current element
    printSubsequencesWithSum(
        a, index + 1,
        currentSum, target, current
    );
}
```

Call:
```cpp
vector<int> arr = {1, 2, 1};
vector<int> current;

printSubsequencesWithSum(arr, 0, 0, 2, current);
```

## Why do we use pop_back()?

`current` is passed by reference, so all recursive calls share the same vector.

After exploring the include branch, `pop_back()` removes the element we added and restores the previous state.

This allows us to explore the exclude branch independently.

## Pass by Value vs Pass by Reference

| Pass by Value | Pass by Reference |
|---|---|
| Each call gets a copy | Calls share the same object |
| Changes don't affect caller | Changes affect shared vector |
| No manual undo required | Often requires backtracking |

## Complexity

- Time: O(N × 2^N), including printing subsequences.
- Auxiliary space: O(N) for recursion stack and current subsequence.
- Number of possible subsequences: 2^N.

## Key Learning

Backtracking follows three steps:

1. Make a choice.
2. Explore recursively.
3. Undo the choice.

This pattern is useful in Combination Sum, Permutations and N-Queens.