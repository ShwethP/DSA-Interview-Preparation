# Q08 – Find the Maximum Value in a Binary Tree

## Problem

Given the root of a binary tree, find the maximum value among all its nodes.

### Example

```text
          10
         /  \
        20   30
       / \
      40  50
```

Output: `50`

## Approach: Recursion (Bottom-Up)

For every node:

1. Find the maximum value in the left subtree.
2. Find the maximum value in the right subtree.
3. Compare both results with the current node's value.
4. Return the largest value.

### Base Condition

If the current node is NULL, return `INT_MIN`.

Why not return 0?

Consider a tree containing only negative values:

```text
       -10
       /  \
     -20   -5
```

If NULL returns 0, then:

`max(-10, 0, 0) = 0`

This is incorrect because 0 is not present in the tree.

Using `INT_MIN` ensures that an empty subtree cannot incorrectly become the maximum.

## C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int maxValue(Node *root)
{
    // Base condition
    if (root == nullptr)
        return INT_MIN;

    // Find maximum in left subtree
    int left = maxValue(root->left);

    // Find maximum in right subtree
    int right = maxValue(root->right);

    // Compare current node and both subtrees
    return max({root->data, left, right});
}
```

## Dry Run

Tree:

```text
          10
         /  \
        20   30
       / \
      40  50
```

### Step 1: Node 40

Both children are NULL.

```cpp
left = INT_MIN;
right = INT_MIN;

return max({40, INT_MIN, INT_MIN}); // 40
```

Returns 40.

### Step 2: Node 50

```cpp
left = INT_MIN;
right = INT_MIN;

return max({50, INT_MIN, INT_MIN}); // 50
```

Returns 50.

### Step 3: Node 20

```cpp
left = 40;
right = 50;

return max({20, 40, 50}); // 50
```

Returns 50.

### Step 4: Node 30

Both children are NULL.

```cpp
left = INT_MIN;
right = INT_MIN;

return max({30, INT_MIN, INT_MIN}); // 30
```

Returns 30.

### Step 5: Node 10 (root)

```cpp
left = 50;
right = 30;

return max({10, 50, 30}); // 50
```

Final answer: `50`.

## Negative Values Test

Tree:

```text
       -10
       /  \
     -20   -5
```

| Node | Returned maximum |
|---|---:|
| -20 | -20 |
| -5 | -5 |
| -10 | -5 |

Final answer: `-5`.

## Connection with Previous Questions

All three problems use the same recursive structure:

```cpp
int left = function(root->left);
int right = function(root->right);
```

The difference is how we combine the returned values.

### Q06 – Maximum Depth

```cpp
return 1 + max(left, right);
```

We select the deeper subtree and add the current node.

### Q07 – Count Nodes

```cpp
return 1 + left + right;
```

We add both subtree counts and the current node.

### Q08 – Maximum Value

```cpp
return max({root->data, left, right});
```

We select the largest value among the current node and both subtrees.

## Complexity Analysis

- **Time Complexity: O(N)** — every node is visited exactly once.
- **Auxiliary Space: O(H)** — recursive call stack, where H is the tree height.
- Worst-case auxiliary space: O(N) for a skewed tree.

## Test Cases

| Input tree | Expected result |
|---|---:|
| Empty tree | INT_MIN (as defined by this implementation) |
| Single node: 10 | 10 |
| 1, 2, 3 | 3 |
| 10, 20, 30, 40, 50 | 50 |
| -10, -20, -5 | -5 |
| 5, -10, -20 | 5 |

## Key Takeaways

1. Every recursive call returns the maximum value in its own subtree.
2. We compare the current node with the results from both children.
3. `INT_MIN` is important when the tree can contain negative values.
4. `max({a, b, c})` compares three values and returns the largest.

**Remember:** The recursive structure stays the same across tree problems. What changes is how we combine the answers returned by the left and right subtrees.