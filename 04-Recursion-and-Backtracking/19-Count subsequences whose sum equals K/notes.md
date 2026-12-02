# Q19 – Count Subsequences Whose Sum Equals K

## 1. Problem Statement

Given an array and a target sum K, count how many subsequences have a sum equal to K.

Example:

```cpp
vector<int> a = {1, 2, 1};
int target = 2;
```

Output:

```text
2
```

Valid subsequences:
- `{1, 1}` → sum = 2
- `{2}` → sum = 2

## 2. Approach – Include / Exclude

For every element, we have two choices:

1. Include the current element.
2. Exclude the current element.

We recursively explore both possibilities.

Unlike Q17, we don't need to store or print the subsequences. We only need their count.

## 3. C++ Solution

Filename: `Recursion/Q19_CountSubsequencesWithSum.cpp`

```cpp
#include <bits/stdc++.h>
using namespace std;

int countSubsequencesWithSum(
    vector<int> &a,
    int index,
    int currentSum,
    int target)
{
    // Base condition
    if (index == a.size())
    {
        if (currentSum == target)
            return 1;

        return 0;
    }

    // Include current element
    int include = countSubsequencesWithSum(
        a, index + 1,
        currentSum + a[index],
        target
    );

    // Exclude current element
    int exclude = countSubsequencesWithSum(
        a, index + 1,
        currentSum,
        target
    );

    // Add both counts
    return include + exclude;
}

int main()
{
    vector<int> a = {1, 2, 1};

    int target = 2;

    int result = countSubsequencesWithSum(
        a, 0, 0, target
    );

    cout << result << endl;

    return 0;
}
```

## 4. Explanation

### A. Base condition

```cpp
if (index == a.size())
{
    if (currentSum == target)
        return 1;

    return 0;
}
```

Once all elements have been processed:
- Return `1` if the sum matches.
- Return `0` otherwise.

Why 1 and 0?

Because we are counting valid subsequences. A valid subsequence contributes one to the count; an invalid one contributes zero.

### B. Include branch

```cpp
int include = countSubsequencesWithSum(
    a, index + 1,
    currentSum + a[index],
    target
);
```

Include the current element and update the sum.

### C. Exclude branch

```cpp
int exclude = countSubsequencesWithSum(
    a, index + 1,
    currentSum,
    target
);
```

Skip the current element. The sum remains unchanged.

### D. Add both results

```cpp
return include + exclude;
```

Both branches must be explored because we need the total number of valid subsequences.

## 5. Understanding Return Propagation

Each recursive call returns an integer.

For example:

```cpp
int include = recursiveCall(...);
int exclude = recursiveCall(...);

return include + exclude;
```

The count from each branch travels upwards.

A parent adds the counts returned by its children. This continues until the original call receives the final count.

Example with `{1, 2}` and target `2`:

| Subsequence | Sum | Contribution |
|---|---:|---:|
| `{1, 2}` | 3 | 0 |
| `{1}` | 1 | 0 |
| `{2}` | 2 | 1 |
| `{}` | 0 | 0 |

Final answer = `0 + 0 + 1 + 0 = 1`.

## 6. Complexity Analysis

- Time: O(2^N), because we explore two choices for each element.
- Auxiliary space: O(N), due to the recursion stack.
- Total possible subsequences: 2^N.

## 7. Important Takeaways

- Return `1` for a valid subsequence.
- Return `0` for an invalid subsequence.
- Explore both include and exclude branches.
- Add their results using `include + exclude`.
- Each recursive call maintains its own parameters and stack frame.

**Core pattern:**

```cpp
return include + exclude;
```

This is the foundation of recursive counting problems.