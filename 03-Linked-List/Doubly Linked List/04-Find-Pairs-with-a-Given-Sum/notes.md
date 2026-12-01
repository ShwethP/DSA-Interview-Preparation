# DLL Q05 – Find Pairs with Given Sum

## Problem
Given a sorted Doubly Linked List and a target value, find all pairs whose sum equals the target.

Example:

Input:
`1 ⇄ 2 ⇄ 3 ⇄ 4 ⇄ 5 ⇄ 6`

Target: `7`

Output:
- (1, 6)
- (2, 5)
- (3, 4)

## Approach 1: Brute Force

Use two nested loops:
1. `temp1` starts at the head.
2. `temp2` starts at `temp1->next`.
3. Check every possible pair.
4. If their sum equals target, store the pair.

### Code

```cpp
vector<pair<int, int>> findPairsBrute(Node *first, int target)
{
    vector<pair<int, int>> ans;

    Node *temp1 = first;

    while (temp1 != nullptr)
    {
        Node *temp2 = temp1->next;

        while (temp2 != nullptr)
        {
            if (temp1->data + temp2->data == target)
                ans.push_back({temp1->data, temp2->data});

            temp2 = temp2->next;
        }

        temp1 = temp1->next;
    }

    return ans;
}
```

Time: O(N²)

Auxiliary Space: O(1), excluding output.

## Approach 2: Optimal Two-Pointer Approach

Requires a sorted DLL.

### Logic

1. Set `left` to the head.
2. Traverse to the tail and set `right` to the tail.
3. Continue while the pointers haven't met or crossed.
4. Calculate `left->data + right->data`.

Three conditions:

- If sum > target: Move `right` backward using `right->prev`.
- If sum < target: Move `left` forward using `left->next`.
- If sum == target: Store the pair and move both pointers.

### Code

```cpp
vector<pair<int, int>> findPairs(Node *first, int val)
{
    vector<pair<int, int>> v;

    if (first == nullptr || first->next == nullptr)
        return v;

    Node *right = first;

    while (right->next != nullptr)
        right = right->next;

    Node *left = first;

    while (left != right && left->prev != right)
    {
        int sum = left->data + right->data;

        if (sum > val)
            right = right->prev;
        else if (sum < val)
            left = left->next;
        else
        {
            v.push_back({left->data, right->data});

            left = left->next;
            right = right->prev;
        }
    }

    return v;
}
```

### Important stopping condition

```cpp
left != right && left->prev != right
```

- `left != right`: Stops when pointers meet (odd-sized list).
- `left->prev != right`: Stops when pointers cross (even-sized list).

### Complexity

- Time: O(N), including tail traversal.
- Auxiliary Space: O(1), excluding output.
- Output Space: O(K), where K is the number of pairs.

## Important Concepts

- Two-pointer approach works because the list is sorted.
- If the sum is too large, move the right pointer backward.
- If the sum is too small, move the left pointer forward.
- Move both pointers after finding a pair.
- The `prev` pointer makes backward traversal possible without reversing the list.

## Edge Cases

- Empty list.
- Single-node list.
- No valid pair.
- Multiple valid pairs.
- Odd-sized DLL.
- Even-sized DLL.
- Duplicate values.