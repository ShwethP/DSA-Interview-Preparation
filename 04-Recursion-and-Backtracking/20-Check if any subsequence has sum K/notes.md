# Q20 – Check Whether a Subsequence With Sum K Exists

## 1. Problem Statement

Given an array and a target sum K, determine whether at least one subsequence has a sum equal to K.

Return:
- `true` if at least one valid subsequence exists.
- `false` if no valid subsequence exists.

Example:

```cpp
vector<int> a = {1, 2, 1};
int target = 2;
```

Output:

```text
true
```

Another example:

```cpp
target = 4;
```

Output:

```text
false
```

## 2. Approach – Include / Exclude

For every element:

1. Include the element and explore recursively.
2. Exclude the element and explore recursively.

If either branch finds a valid subsequence, the answer is `true`.

## 3. C++ Solution

Filename: `Recursion/Q20_SubsequenceSumExists.cpp`

```cpp
#include <bits/stdc++.h>
using namespace std;

bool subsequenceSumExists(
    vector<int> &a,
    int index,
    int currentSum,
    int target)
{
    // Base condition
    if (index == a.size())
    {
        return currentSum == target;
    }

    // Include current element
    bool include = subsequenceSumExists(
        a, index + 1,
        currentSum + a[index],
        target
    );

    // Exclude current element
    bool exclude = subsequenceSumExists(
        a, index + 1,
        currentSum,
        target
    );

    // Return true if either branch succeeds
    return include || exclude;
}

int main()
{
    vector<int> a = {1, 2, 1};

    int target = 2;

    bool result = subsequenceSumExists(
        a, 0, 0, target
    );

    cout << boolalpha << result << endl;

    return 0;
}
```

## 4. Explanation

### A. Base condition

```cpp
if (index == a.size())
{
    return currentSum == target;
}
```

Once every element has been processed, compare the current sum with the target.

This comparison itself returns a Boolean:
- `true` when both values match.
- `false` otherwise.

### B. Include branch

```cpp
bool include = subsequenceSumExists(
    a, index + 1,
    currentSum + a[index],
    target
);
```

Explore the possibility of selecting the current element.

### C. Exclude branch

```cpp
bool exclude = subsequenceSumExists(
    a, index + 1,
    currentSum,
    target
);
```

Explore the possibility of skipping the current element.

### D. Logical OR

```cpp
return include || exclude;
```

The logical OR operator (`||`) returns true if at least one operand is true.

| Include | Exclude | Result |
|---|---|---|
| false | false | false |
| true | false | true |
| false | true | true |
| true | true | true |

If neither branch finds a valid subsequence, the result is false.

## 5. Short-Circuit Evaluation

C++ evaluates `||` from left to right.

For example:

```cpp
return include || exclude;
```

If `include` is already true, C++ does not evaluate `exclude`.

This is called short-circuit evaluation.

Important: This is different from writing two separate statements:

```cpp
bool include = recursiveCall(...);
bool exclude = recursiveCall(...);
return include || exclude;
```

In this version, both recursive calls execute before the OR operation.

## 6. Complexity Analysis

- Worst-case time: O(2^N).
- Auxiliary space: O(N), due to the recursion stack.

If we use short-circuit evaluation directly, some branches may be skipped when a solution is found.

## 7. Important Takeaways

- Use `bool` when the requirement is to check whether a solution exists.
- The base condition can directly return a comparison.
- Use logical OR (`||`) because either branch can provide a valid answer.
- Short-circuit evaluation can stop unnecessary exploration.

**Core pattern:**

```cpp
return include || exclude;
```

This pattern is useful in decision-making and existence-checking problems.