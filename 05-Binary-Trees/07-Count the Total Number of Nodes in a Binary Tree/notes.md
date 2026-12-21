# Q07 – Count Total Nodes in a Binary Tree

## Problem

Given the root of a binary tree, count the total number of nodes.

Every node must be counted, including the root, internal nodes and leaf nodes.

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

Output: `5`

## Approach: Recursion

For every node:

1. Count all nodes in its left subtree.
2. Count all nodes in its right subtree.
3. Add both counts.
4. Add 1 for the current node.

### Base condition

If the current node is NULL, return 0 because there is no node to count.

## C++ Code

```cpp
int countNodes(Node *root)
{
    if (root == nullptr)
        return 0;

    int left = countNodes(root->left);
    int right = countNodes(root->right);

    return 1 + left + right;
}
```

## Dry Run

Tree:

```text
          1
         / \
        2   3
       /
      4
     /
    5
```

### Node 5

Both children are NULL.

`1 + 0 + 0 = 1`

Returns 1.

### Node 4

Left subtree contains node 5; right is NULL.

`1 + 1 + 0 = 2`

Returns 2.

### Node 2

Left subtree returns 2; right is NULL.

`1 + 2 + 0 = 3`

Returns 3.

### Node 3

Both children are NULL.

`1 + 0 + 0 = 1`

Returns 1.

### Node 1 (root)

Left returns 3; right returns 1.

`1 + 3 + 1 = 5`

Final answer: 5.

## Connection with Maximum Depth (Q06)

Both problems use the same recursive structure:

```cpp
int left = function(root->left);
int right = function(root->right);
```

The difference is how the results are combined.

**Maximum Depth:**

```cpp
return 1 + max(left, right);
```

We take the larger subtree depth because we want the longest path.

**Count Nodes:**

```cpp
return 1 + left + right;
```

We add both subtree counts because we want every node.

## Complexity

- Time: O(N), because every node is visited once.
- Auxiliary space: O(H), due to the recursive call stack.
- Worst-case auxiliary space: O(N) for a skewed tree.

## Test Cases

| Tree | Expected count |
|---|---:|
| Empty tree | 0 |
| Single node | 1 |
| Root with two children | 3 |
| Three-node skewed tree | 3 |
| Example tree above | 5 |

## Key Takeaway

Every recursive call returns the total number of nodes in its own subtree.

Formula:

`countNodes(root) = 1 + countNodes(root->left) + countNodes(root->right)`

The current node contributes 1, and both child subtrees contribute their respective counts.