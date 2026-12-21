# Q06 – Maximum Depth / Height of a Binary Tree

## Problem

Given the root of a binary tree, find its maximum depth.

Maximum depth is the number of nodes along the longest path from the root node to a leaf node.

### Example

```text
          1
         / \
        2   3
       /
      4
     /
    5
```

Output: `4`

The longest path is `1 → 2 → 4 → 5`, containing four nodes.

---

## Approach: Recursion (Bottom-Up)

### Main idea

For every node:

1. Calculate the depth of its left subtree.
2. Calculate the depth of its right subtree.
3. Take the greater depth.
4. Add 1 for the current node.

### Base condition

If the current node is `nullptr`, return `0`.

A NULL node contributes no depth.

### C++ Code

```cpp
int maxDepth(Node *root)
{
    // Base condition
    if (root == nullptr)
        return 0;

    // Find left subtree depth
    int left = maxDepth(root->left);

    // Find right subtree depth
    int right = maxDepth(root->right);

    // Return greater depth + current node
    return max(left, right) + 1;
}
```

---

## Dry Run

Consider:

```text
          1
         / \
        2   3
       /
      4
     /
    5
```

Recursion first travels down to node 5.

### Step 1: Node 5

Both children are NULL.

```cpp
left = 0;
right = 0;

return max(0, 0) + 1; // 1
```

Node 5 returns `1`.

### Step 2: Node 4

```cpp
left = 1;  // Node 5
right = 0; // NULL

return max(1, 0) + 1; // 2
```

Node 4 returns `2`.

### Step 3: Node 2

```cpp
left = 2;  // Node 4
right = 0; // NULL

return max(2, 0) + 1; // 3
```

Node 2 returns `3`.

### Step 4: Node 3

```cpp
left = 0;
right = 0;

return max(0, 0) + 1; // 1
```

Node 3 returns `1`.

### Step 5: Node 1 (root)

```cpp
left = 3;  // Node 2
right = 1; // Node 3

return max(3, 1) + 1; // 4
```

Final answer: `4`

### Values returned by nodes

| Node | Returned depth |
|---|---:|
| 5 | 1 |
| 4 | 2 |
| 2 | 3 |
| 3 | 1 |
| 1 | 4 |

---

## Important Concepts

### 1. Why do we add 1?

The recursive calls calculate the depth of the child subtrees. We add `1` to include the current node.

```cpp
return max(left, right) + 1;
```

### 2. Why use max()?

We need the longest path, not the shortest one.

Therefore, we select the greater of the left and right subtree depths.

### 3. Why is this bottom-up recursion?

The function reaches the leaf nodes first. Their results are returned to their parents, which calculate their own depths.

The process continues until the root receives the final answer.

### 4. Leaf node depth

A leaf node has no children:

```cpp
left = 0;
right = 0;
```

Therefore:

```cpp
max(0, 0) + 1 = 1;
```

Every leaf node has a depth of 1 when counting nodes.

---

## Complexity Analysis

- **Time Complexity: O(N)** — every node is visited exactly once.
- **Auxiliary Space: O(H)** — recursive call stack, where H is the height of the tree.
- Worst-case auxiliary space: O(N) for a completely skewed tree.
- Balanced tree: O(log N) recursion stack.

---

## Test Cases

| Tree | Expected depth |
|---|---:|
| Empty tree | 0 |
| Single node | 1 |
| Root with two children | 2 |
| Three-node skewed tree | 3 |
| Example tree above | 4 |

---

## Key Takeaway

Maximum depth follows this formula:

```cpp
maxDepth(root) =
    1 + max(maxDepth(root->left),
            maxDepth(root->right));
```

Remember:

- NULL returns 0.
- Leaf returns 1.
- Parent returns 1 + maximum child depth.

This is a fundamental bottom-up recursion pattern used in many binary tree problems.