# Q09 – Check Whether a Binary Tree Is Balanced

## Problem Statement

Given the root of a binary tree, determine whether it is height-balanced.

A binary tree is height-balanced if, for every node, the difference between the heights of its left and right subtrees is at most 1.

Formula:

`abs(leftHeight - rightHeight) <= 1`

The condition must be satisfied at every node.

## Example 1 – Balanced Tree

```text
          1
         / \
        2   3
       / \ / \
      4  5 6  7
```

Every node has a left-right subtree height difference of 0.

Output: `true`

## Example 2 – Balanced Tree

```text
          1
         / \
        2   3
       /
      4
```

At node 1:

- Left height = 2
- Right height = 1
- Difference = 1

At node 2:

- Left height = 1
- Right height = 0
- Difference = 1

Output: `true`

## Example 3 – Unbalanced Tree

```text
          1
         /
        2
       /
      3
     /
    4
```

At node 1:

- Left height = 3
- Right height = 0
- Difference = 3

Output: `false`

---

## Approach 1 – Brute Force

### Logic

For every node:

1. Calculate the height of its left subtree using `maxDepth()`.
2. Calculate the height of its right subtree.
3. Check whether the difference is at most 1.
4. Recursively check whether the left subtree is balanced.
5. Recursively check whether the right subtree is balanced.
6. Return true only if all three conditions are true.

### Code

```cpp
bool isBalanced(Node *root)
{
    if (root == nullptr)
        return true;

    int leftHeight = maxDepth(root->left);
    int rightHeight = maxDepth(root->right);

    bool leftBalanced = isBalanced(root->left);
    bool rightBalanced = isBalanced(root->right);

    return leftBalanced &&
           rightBalanced &&
           abs(leftHeight - rightHeight) <= 1;
}
```

### Understanding the conditions

`leftBalanced` checks whether the left subtree is balanced.

`rightBalanced` checks whether the right subtree is balanced.

`abs(leftHeight - rightHeight) <= 1` checks the current node.

All three must be true.

### Complexity

- Time: O(N²) worst case because subtree heights are recalculated repeatedly.
- Auxiliary space: O(H) for recursive calls.

---

## Approach 2 – Optimized Recursion

### Main idea

Calculate height and check balance together.

Instead of traversing the tree separately for height and balance, each recursive call returns:

- A non-negative height if the subtree is balanced.
- `-1` if the subtree is unbalanced.

### Code

```cpp
int checkHeight(Node *root)
{
    // Base condition
    if (root == nullptr)
        return 0;

    // Left subtree
    int left = checkHeight(root->left);

    if (left == -1)
        return -1;

    // Right subtree
    int right = checkHeight(root->right);

    if (right == -1)
        return -1;

    // Check current node
    if (abs(left - right) > 1)
        return -1;

    // Return height
    return 1 + max(left, right);
}

bool isBalanced(Node *root)
{
    return checkHeight(root) != -1;
}
```

### Why return -1?

A valid subtree height cannot be negative.

Therefore, `-1` is used as a special signal that the subtree is unbalanced.

When a parent receives `-1` from either child, it immediately returns `-1`.

This avoids unnecessary calculations.

### Dry Run

Tree:

```text
          1
         / \
        2   3
       / \
      4   5
```

Node 4:
- Left = 0
- Right = 0
- Returns 1.

Node 5:
- Left = 0
- Right = 0
- Returns 1.

Node 2:
- Left = 1
- Right = 1
- Difference = 0
- Returns 2.

Node 3:
- Left = 0
- Right = 0
- Returns 1.

Node 1:
- Left = 2
- Right = 1
- Difference = 1
- Returns 3.

Finally:

`checkHeight(root) != -1`

Returns true.

### Unbalanced dry run

```text
          1
         /
        2
       /
      3
     /
    4
```

Node 4 returns height 1.

Node 3 returns height 2.

Node 2 receives left = 2 and right = 0.

Difference = 2.

Since 2 is greater than 1, node 2 returns `-1`.

Node 1 receives `-1` and immediately returns `-1`.

Final answer: false.

---

## Brute Force vs Optimized

| Feature | Brute force | Optimized |
|---|---|---|
| Height calculation | Separate calls | Combined |
| Repeated traversal | Yes | No |
| Time | O(N²) worst case | O(N) |
| Auxiliary space | O(H) | O(H) |
| Return type of helper | Boolean | Height or -1 |

## Test Cases

| Test case | Expected |
|---|---|
| Empty tree | true |
| Single node | true |
| Root with two leaf children | true |
| Root with one child | true |
| Three-node skewed tree | false |
| Four-node skewed tree | false |
| Perfect binary tree | true |
| Equal-height subtrees with an unbalanced internal subtree | false |

## Key Takeaways

1. A balanced tree must satisfy the height difference condition at every node.
2. Checking only the root is insufficient.
3. Both left and right subtrees must independently be balanced.
4. Brute force repeatedly calculates heights.
5. Optimized recursion calculates height and balance in the same traversal.
6. `-1` signals an unbalanced subtree.
7. The optimized solution takes O(N) time and O(H) auxiliary space.

## Connection with Previous Questions

Q06 – Maximum Depth:

`return 1 + max(left, right);`

Q07 – Count Nodes:

`return 1 + left + right;`

Q08 – Maximum Value:

`return max({root->data, left, right});`

Q09 – Balanced Tree:

`return -1` if unbalanced, otherwise `1 + max(left, right)`.

The recursive structure is familiar, but the information returned by each call changes according to the problem.