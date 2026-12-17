
# Q22 – Combination Sum II

## Problem statement

Given an array of candidates and a target, find all unique combinations whose sum equals the target.

Rules:
- Each array element can be selected only once.
- The array can contain duplicate values.
- The output must not contain duplicate combinations.

Example:

Input:
`candidates = {10,1,2,7,6,1,5}`, `target = 8`

Output:
- `{1,1,6}`
- `{1,2,5}`
- `{1,7}`
- `{2,6}`

---

## 1. Brute-force approach

Generate all possible subsets using include/exclude recursion.

For every subset:
1. Check whether its sum equals the target.
2. If it does, sort the selected elements.
3. Insert it into a `set<vector<int>>` to avoid duplicate combinations.

Why a set?

For example, selecting either of two identical `1` elements with `2` can produce `{1,2}`. The set stores that combination only once.

Brute-force code:

```cpp
void bruteForce(
    int index,
    vector<int> &a,
    int sum,
    int target,
    vector<int> &current,
    set<vector<int>> &result)
{
    if (index == a.size())
    {
        if (sum == target)
        {
            vector<int> temp = current;
            sort(temp.begin(), temp.end());
            result.insert(temp);
        }
        return;
    }

    // Include
    current.push_back(a[index]);

    bruteForce(
        index + 1, a, sum + a[index],
        target, current, result
    );

    current.pop_back();

    // Exclude
    bruteForce(
        index + 1, a, sum,
        target, current, result
    );
}
```

Time: O(2^N) subset exploration, plus overhead for copying, sorting and set insertion.

Auxiliary recursion space: O(N), excluding result storage.

---

## 2. Optimal approach – Sorting + Loop + Recursion

Instead of generating duplicate combinations and removing them afterwards, avoid generating them.

### Step 1: Sort

```cpp
sort(a.begin(), a.end());
```

Sorting places equal values next to each other, making duplicate detection easy.

### Step 2: Loop through available candidates

```cpp
for (int i = index; i < a.size(); i++)
```

The loop explores every possible next candidate.

### Step 3: Skip duplicate choices

```cpp
if (i > index && a[i] == a[i - 1])
    continue;
```

Meaning:
- `i > index`: We are not at the first choice of this recursion level.
- `a[i] == a[i - 1]`: The current candidate duplicates the previous one.
- `continue`: Skip this duplicate branch.

Important: We only skip duplicates at the same recursion level. We can still select equal values at different recursion levels, allowing `{1,1,6}`.

### Step 4: Prune oversized candidates

```cpp
if (a[i] > target)
    break;
```

Because the array is sorted, no later candidate can fit either.

### Step 5: Take, recurse, undo

```cpp
current.push_back(a[i]);

combinationSum2(
    i + 1, a, target - a[i], current, result
);

current.pop_back();
```

We use `i + 1` because each element can be selected only once.

---

## 3. Complete optimal code

```cpp
void combinationSum2(
    int index,
    vector<int> &a,
    int target,
    vector<int> &current,
    vector<vector<int>> &result)
{
    if (target == 0)
    {
        result.push_back(current);
        return;
    }

    for (int i = index; i < a.size(); i++)
    {
        if (i > index && a[i] == a[i - 1])
            continue;

        if (a[i] > target)
            break;

        current.push_back(a[i]);

        combinationSum2(
            i + 1, a, target - a[i], current, result
        );

        current.pop_back();
    }
}
```

In `main()`:

```cpp
sort(a.begin(), a.end());

vector<int> current;
vector<vector<int>> result;

combinationSum2(0, a, target, current, result);
```

The result vector is passed by reference and populated directly. The function does not return a vector.

---

## 4. Understanding loop + recursion

Loop:
- Decides which candidate to choose next.
- Tries every available candidate from the current index.

Recursion:
- Explores all combinations possible after choosing a candidate.
- Each recursive call has its own index and target.

Backtracking:
- `push_back()` makes a choice.
- Recursive call explores it.
- `pop_back()` undoes it so another choice can be explored.

When a recursive call returns, its parent's loop resumes from the next iteration.

---

## 5. Q21 vs Q22

| Feature | Combination Sum (Q21) | Combination Sum II (Q22) |
|---|---|---|
| Reuse | Unlimited | Only once |
| Take recursion index | Same index | i + 1 |
| Duplicate input values | Not the main concern | Must handle |
| Sorting | Not necessary | Used for duplicate skipping |
| Main structure | Include/exclude recursion | Loop + recursion |

---

## 6. Complexity

- Sorting: O(N log N).
- Worst-case search: O(2^N) branches.
- Auxiliary recursion and current combination: O(N).
- Output storage: Depends on the number and sizes of unique combinations.

The worst-case search is still exponential, but sorting, duplicate skipping and pruning reduce unnecessary exploration.

---

## 7. Important test cases

1. `{10,1,2,7,6,1,5}`, target 8 → `{1,1,6}`, `{1,2,5}`, `{1,7}`, `{2,6}`.
2. `{1,1,1,1,1}`, target 2 → `{1,1}` only.
3. `{2,5,2,1,2}`, target 5 → `{1,2,2}`, `{5}`.
4. `{2,3,5}`, target 1 → empty result.
5. `{1,2,3}`, target 6 → `{1,2,3}`.
6. `{1,2,3}`, target 0 → empty combination.
7. `{1,1,2,2}`, target 4 → `{1,1,2}`, `{2,2}`.

## Key interview takeaway

**Q21:** Take the element and stay at the same index because reuse is allowed.

**Q22:** Take the element and move to the next index because reuse is not allowed.

**Q22 duplicate prevention:** Sort first, then skip equal candidates at the same recursion level using `i > index && a[i] == a[i-1]`.

No map or set is required in the optimal solution.
