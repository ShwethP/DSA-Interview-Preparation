
# Q26 – Permutations II (Unique Permutations)

## Problem Statement

Given an integer array that may contain duplicate elements, return all possible unique permutations.

Every element must be used exactly once in each permutation.

The output must not contain duplicate permutations.

### Example

Input:

```cpp
a = {1, 1, 2};
```

Output:

```text
{1, 1, 2}
{1, 2, 1}
{2, 1, 1}
```

Total unique permutations = 3.

## 1. Difference Between Q25 and Q26

**Q25 – Permutations**
- Input contains distinct elements.
- Every arrangement is naturally unique.
- We use a frequency/visited array.

**Q26 – Permutations II**
- Input may contain duplicate elements.
- Different index selections can produce identical value arrangements.
- We use sorting and an additional duplicate-skipping condition.

## 2. Approach – Sorting + Frequency Array + Backtracking

We follow these steps:

1. Sort the input array.
2. Maintain a `current` vector to build the permutation.
3. Maintain a `frequency` array to track used elements.
4. Try every unused element.
5. Skip duplicate choices using a condition.
6. Recursively explore the remaining positions.
7. Backtrack and restore the state.

### Step 1: Sort the array

```cpp
sort(a.begin(), a.end());
```

Sorting places identical elements next to each other.

Example:

```text
Original: {2, 1, 2}
Sorted:   {1, 2, 2}
```

This allows us to identify duplicates by comparing adjacent elements.

### Step 2: Base condition

```cpp
if (current.size() == a.size())
{
    result.push_back(current);
    return;
}
```

When the current permutation contains all N elements, we have completed one permutation.

Store it and return.

### Step 3: Try every element

```cpp
for (int i = 0; i < a.size(); i++)
```

We start from index zero in every recursive call because any unused element can be selected next.

### Step 4: Skip already-used elements

```cpp
if (frequency[i] == 1)
    continue;
```

A frequency value of:
- `1`: Element is already used.
- `0`: Element is available.

We cannot use the same array position twice in one permutation.

### Step 5: Skip duplicate choices

```cpp
if (i > 0 &&
    a[i] == a[i - 1] &&
    frequency[i - 1] == 0)
{
    continue;
}
```

This is the most important condition in Q26.

Understand each part:

**`i > 0`**

There must be a previous element to compare with.

**`a[i] == a[i - 1]`**

The current element is equal to the previous element.

**`frequency[i - 1] == 0`**

The previous identical element has not been used in the current permutation path.

When all three conditions are true, we skip the current element.

### Why does this work?

Consider:

```text
Index:  0  1  2
Value:  1  1  2
```

At the beginning:

```text
frequency = {0, 0, 0}
```

If we try index 1 before index 0:

- `i > 0` is true.
- `a[1] == a[0]` is true.
- `frequency[0] == 0` is true.

Therefore, we skip index 1.

But after selecting index 0:

```text
frequency = {1, 0, 0}
```

Now index 1 is allowed because `frequency[0] == 1`.

This means:
- We cannot select the second identical element before the first.
- We can select both identical elements in the same permutation.
- We avoid generating duplicate permutations caused by swapping identical elements.

### Step 6: Choose the element

```cpp
current.push_back(a[i]);
frequency[i] = 1;
```

Add the selected element and mark its position as used.

### Step 7: Recursive call

```cpp
generatePermutations(a, current, frequency, result);
```

Explore all possible arrangements using the remaining unused elements.

### Step 8: Backtracking

```cpp
frequency[i] = 0;
current.pop_back();
```

Undo the selection.

The element becomes available again for other permutations.

## 3. Complete Code

```cpp
void generatePermutations(
    vector<int> &a,
    vector<int> &current,
    vector<int> &frequency,
    vector<vector<int>> &result)
{
    if (current.size() == a.size())
    {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < a.size(); i++)
    {
        if (frequency[i] == 1)
            continue;

        if (i > 0 &&
            a[i] == a[i - 1] &&
            frequency[i - 1] == 0)
        {
            continue;
        }

        current.push_back(a[i]);
        frequency[i] = 1;

        generatePermutations(a, current, frequency, result);

        frequency[i] = 0;
        current.pop_back();
    }
}
```

Call:

```cpp
sort(a.begin(), a.end());

vector<int> current;
vector<int> frequency(a.size(), 0);
vector<vector<int>> result;

generatePermutations(a, current, frequency, result);
```

## 4. Q24 vs Q26 – Important Difference

Both problems use sorting and duplicate skipping, but the conditions are different.

**Q24 – Subsets II**

```cpp
if (i > index && a[i] == a[i - 1])
    continue;
```

Skip duplicate choices at the same recursion level.

**Q26 – Permutations II**

```cpp
if (i > 0 &&
    a[i] == a[i - 1] &&
    frequency[i - 1] == 0)
{
    continue;
}
```

Ensure identical elements are selected in a consistent order within a permutation.

Do not mix these two conditions.

## 5. Complexity Analysis

Let N be the number of input elements.

If all elements are distinct:
- Number of permutations = N!
- Time complexity = O(N × N!), including copying each permutation.
- Auxiliary space = O(N), for recursion, current and frequency.
- Output space = O(N × N!).

If elements contain duplicates, the number of unique permutations is:

N! / (f1! × f2! × ... × fk!)

Where f1, f2, etc. represent the frequencies of each distinct value.

## 6. Test Cases

| Input | Expected unique permutation count |
|---|---:|
| `{1,1,2}` | 3 |
| `{1,2,2}` | 3 |
| `{1,1,2,2}` | 6 |
| `{1,2,3}` | 6 |
| `{1}` | 1 |
| `{1,1,1}` | 1 |
| `{1,1,2,3}` | 12 |
| `{}` | 1 |
| `{2,2,3,3}` | 6 |
| `{-1,-1,0}` | 3 |

## Key Learnings

- Sorting makes duplicates adjacent.
- Frequency tracks used positions, not used values.
- The duplicate condition ensures identical elements are selected in a consistent order.
- Backtracking restores both the current permutation and frequency state.
- Q25 and Q26 use the same general recursion structure; Q26 adds duplicate handling.
