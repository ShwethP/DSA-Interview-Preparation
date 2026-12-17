
# Q23 – Subset Sums

## Problem Statement

Given an array of N integers, generate the sum of every possible subset and return all those sums.

Example:

Input: `a = {2, 3}`

Possible subsets:

- `{2, 3}` → 5
- `{2}` → 2
- `{3}` → 3
- `{}` → 0

Output: `{5, 2, 3, 0}`

The order does not matter. Duplicate sums are allowed because different subsets can have the same sum.

## Approach – Recursion (Include / Exclude)

For every element, we have two choices:

1. Include the element in the current subset.
2. Exclude the element from the current subset.

We recursively explore both choices.

### Code

```cpp
void subsetSums(
    int index,
    vector<int> &a,
    int currentSum,
    vector<int> &result)
{
    if (index == a.size())
    {
        result.push_back(currentSum);
        return;
    }

    // Include current element
    subsetSums(index + 1, a, currentSum + a[index], result);

    // Exclude current element
    subsetSums(index + 1, a, currentSum, result);
}
```

Call:

```cpp
vector<int> result;
subsetSums(0, a, 0, result);
```

## Understanding the Parameters

- `index`: The element currently being considered.
- `a`: Original input array.
- `currentSum`: Sum of the elements included so far.
- `result`: Stores the sum of every completed subset.

## Base Condition

```cpp
if (index == a.size())
{
    result.push_back(currentSum);
    return;
}
```

When index reaches the array size, every element has been considered. We have reached one complete subset, so we store its sum.

The empty subset is also included, which contributes a sum of zero.

## Understanding Include and Exclude

Include:

```cpp
subsetSums(index + 1, a, currentSum + a[index], result);
```

We add the current element to the sum and move to the next index.

Exclude:

```cpp
subsetSums(index + 1, a, currentSum, result);
```

We leave the sum unchanged and move to the next index.

Both branches are explored.

## Why No pop_back() Is Needed

Here, `currentSum` is an integer passed by value.

Every recursive call receives its own copy. Updating the sum in the include branch does not affect the exclude branch.

Unlike earlier backtracking questions where a shared vector was passed by reference, we do not need to undo a change here.

## Dry Run

Input: `{2, 3}`

Starting call:

```cpp
subsetSums(0, a, 0, result);
```

Execution:

1. Include 2 → sum = 2.
2. Include 3 → sum = 5 → store 5.
3. Exclude 3 → sum = 2 → store 2.
4. Exclude 2 → sum = 0.
5. Include 3 → sum = 3 → store 3.
6. Exclude 3 → sum = 0 → store 0.

Final result: `{5, 2, 3, 0}`.

## Complexity

- Time Complexity: O(2^N), because every element has two choices and there are 2^N subsets.
- Auxiliary Space: O(N), due to recursion depth.
- Result Space: O(2^N), because we store one sum for each subset.

## Important Learnings

- Every element has an include and exclude choice.
- A base case represents one completed subset.
- We store the sum when all elements have been considered.
- No target sum is involved in this problem.
- Duplicate sums must be retained.
- The empty subset contributes zero.
- `currentSum` is passed by value, so no manual backtracking is required.

## Test Cases

| Input | Expected sums (any order) |
|---|---|
| `{2, 3}` | `{0, 2, 3, 5}` |
| `{1, 2, 3}` | `{0, 1, 2, 3, 3, 4, 5, 6}` |
| `{5}` | `{0, 5}` |
| `{}` | `{0}` |
| `{1, 1}` | `{0, 1, 1, 2}` |
| `{-1, 2}` | `{0, -1, 2, 1}` |
