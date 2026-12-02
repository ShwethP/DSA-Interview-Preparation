# Q18 – Print Any One Subsequence Whose Sum Equals K

## 1. Problem Statement

Given an array of integers and a target sum K, find and print only ONE subsequence whose elements add up to K.

Once one valid subsequence is found, stop exploring further possibilities.

### Example

```cpp
vector<int> a = {1, 2, 1};
int target = 2;
```

One valid output:

```text
1 1
```

Another valid answer could be:

```text
2
```

Both are correct. We only need to print one.

---

## 2. Concept – Include / Exclude

For every element, we have two choices:

1. Include the current element in the subsequence.
2. Exclude the current element from the subsequence.

We maintain:

- `index`: Current position in the array.
- `currentSum`: Sum of selected elements.
- `target`: Required sum.
- `current`: Stores the currently selected elements.

## 3. C++ Solution

Filename: `Recursion/Q18_OneSubsequenceWithSum.cpp`

```cpp
#include <bits/stdc++.h>
using namespace std;

bool printOneSubsequence(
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
            return true;
        }

        return false;
    }

    // Include current element
    current.push_back(a[index]);

    if (printOneSubsequence(
            a, index + 1,
            currentSum + a[index],
            target, current))
    {
        return true;
    }

    // Backtrack: undo the inclusion
    current.pop_back();

    // Exclude current element
    if (printOneSubsequence(
            a, index + 1,
            currentSum,
            target, current))
    {
        return true;
    }

    return false;
}

int main()
{
    vector<int> a = {1, 2, 1};
    vector<int> current;

    int target = 2;

    bool found = printOneSubsequence(
        a, 0, 0, target, current
    );

    if (!found)
        cout << "No subsequence found";

    return 0;
}
```

---

## 4. Explanation of the Code

### A. Why is the return type bool?

```cpp
bool printOneSubsequence(...)
```

We use `bool` because the function needs to communicate whether it found a valid subsequence.

It can return:

- `true`: A valid subsequence was found.
- `false`: No valid subsequence was found in the explored branch.

### B. Base condition

```cpp
if (index == a.size())
{
    if (currentSum == target)
    {
        // Print current subsequence
        return true;
    }

    return false;
}
```

When `index == a.size()`, we have processed every element.

Now:
- If the sum matches the target, print the subsequence and return `true`.
- Otherwise, return `false`.

### C. Include branch

```cpp
current.push_back(a[index]);

if (printOneSubsequence(
        a, index + 1,
        currentSum + a[index],
        target, current))
{
    return true;
}
```

Steps:

1. Add the current element.
2. Move to the next index.
3. Update the sum.
4. Explore the include branch.
5. If that branch finds an answer, return `true` immediately.

### D. Backtracking

```cpp
current.pop_back();
```

If the include branch returns `false`, remove the element we added.

This restores the vector to its previous state before exploring the exclude branch.

Remember: `current` is passed by reference, so recursive calls share the same vector.

### E. Exclude branch

```cpp
if (printOneSubsequence(
        a, index + 1,
        currentSum,
        target, current))
{
    return true;
}
```

We skip the current element and move to the next index without changing the sum.

If the exclude branch finds an answer, return `true`.

### F. If neither branch succeeds

```cpp
return false;
```

This means neither including nor excluding the current element led to a valid answer.

---

## 5. The Most Important Concept – True Propagation

Consider:

```cpp
if (recursiveCall())
{
    return true;
}
```

Suppose a deep recursive call finds a valid subsequence.

It returns `true` to its parent.

The parent receives `true` and also returns `true`.

The next parent does the same.

This continues until the original function call receives `true`.

Therefore, the remaining branches are skipped.

Think of it as passing a success signal upwards through the recursion tree.

---

## 6. Difference Between Q17 and Q18

| Feature | Q17 | Q18 |
|---|---|---|
| Requirement | Print all valid subsequences | Print only one valid subsequence |
| Return type | `void` | `bool` |
| Explore include branch | Yes | Yes |
| Explore exclude branch | Yes | Only if include fails |
| Backtracking | Yes | Yes |
| Stop after finding answer | No | Yes |

---

## 7. Dry Run

Input:

```cpp
a = {1, 2, 1};
target = 2;
```

We explore the include branch first.

| Decision | Current subsequence | Sum | Result |
|---|---|---:|---|---|
| Start | `{}` | 0 | Continue |
| Include 1 | `{1}` | 1 | Continue |
| Include 2 | `{1, 2}` | 3 | Not a match |
| Include last 1 | `{1, 2, 1}` | 4 | Not a match |
| Exclude last 1 | `{1, 2}` | 3 | Not a match |
| Backtrack and exclude 2 | `{1}` | 1 | Continue |
| Include last 1 | `{1, 1}` | 2 | Match! |

We print:

```text
1 1
```

The base call returns `true`.

That `true` travels back through the recursive calls, stopping further exploration.

---

## 8. Complexity Analysis

Let N be the number of elements.

**Time Complexity:**
- Worst case: O(N × 2^N), including printing the selected subsequence.
- There can be up to 2^N possible subsequences.
- In the best case, we may find an answer much earlier.

**Auxiliary Space Complexity:**
- O(N) recursion stack.
- O(N) current subsequence.
- Overall auxiliary space: O(N).

---

## 9. Important Interview Takeaways

1. Use `void` when you need to explore and print all possible answers.
2. Use `bool` when you need to find one answer and stop.
3. `true` can propagate from a deep recursive call to the original call.
4. `pop_back()` restores the previous state when using a shared vector by reference.
5. Include/exclude is a fundamental recursion and backtracking pattern.
6. Do not stop early just because `currentSum > target` when negative numbers may exist.

### Patterns learned so far

- Q16: Generate all subsequences.
- Q17: Generate all subsequences satisfying a sum condition.
- Q18: Find only one subsequence satisfying a sum condition.