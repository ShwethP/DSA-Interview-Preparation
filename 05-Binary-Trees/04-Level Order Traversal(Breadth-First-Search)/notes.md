# Q04 – Level Order Traversal (Binary Trees)

## 1. Problem Statement

Given the root of a binary tree, return the values of its nodes in level order.

Level order means:
- Visit the root first.
- Visit all nodes at level 1.
- Visit all nodes at level 2.
- Continue until all nodes are visited.

This traversal is also called Breadth-First Search (BFS).

## 2. Example

Input tree:

```text
          1
         / \
        2   3
       / \   \
      4   5   6
```

Expected output:

```text
1 2 3 4 5 6
```

## 3. Approach – BFS using Queue

Unlike preorder, inorder and postorder, which use recursion naturally, level order traversal commonly uses a queue.

A queue follows FIFO:

First In, First Out.

### Algorithm

1. If root is nullptr, return an empty result.
2. Create a queue of `Node*`.
3. Insert the root into the queue.
4. While the queue is not empty:
   - Get the front node.
   - Remove it from the queue.
   - Add its data to the result.
   - If its left child exists, insert it.
   - If its right child exists, insert it.
5. Return the result.

## 4. Complete C++ Code

```cpp
vector<int> levelOrder(Node *root)
{
    vector<int> result;

    if (root == nullptr)
        return result;

    queue<Node *> q;

    q.push(root);

    while (!q.empty())
    {
        Node *temp = q.front();
        q.pop();

        result.push_back(temp->data);

        if (temp->left != nullptr)
            q.push(temp->left);

        if (temp->right != nullptr)
            q.push(temp->right);
    }

    return result;
}
```

## 5. Understanding the Important Operations

### `queue<Node*> q`

Creates a queue that stores addresses of tree nodes.

We use pointers because we need access to each node's data and children.

### `q.push(root)`

Inserts the root node into the queue.

### `q.front()`

Returns the node currently at the front without removing it.

### `q.pop()`

Removes the front node from the queue.

### `while (!q.empty())`

Keeps processing nodes until every discovered node has been processed.

### Insert left and right children

```cpp
if (temp->left != nullptr)
    q.push(temp->left);

if (temp->right != nullptr)
    q.push(temp->right);
```

The insertion order determines the order in which nodes at the same level are visited.

Left first gives normal left-to-right level order.

Right first gives right-to-left ordering within each level.

## 6. Dry Run

Tree:

```text
          1
         / \
        2   3
       / \   \
      4   5   6
```

| Step | Processed node | Queue after processing | Result |
|---|---|---|---|
| 1 | 1 | 2, 3 | 1 |
| 2 | 2 | 3, 4, 5 | 1, 2 |
| 3 | 3 | 4, 5, 6 | 1, 2, 3 |
| 4 | 4 | 5, 6 | 1, 2, 3, 4 |
| 5 | 5 | 6 | 1, 2, 3, 4, 5 |
| 6 | 6 | Empty | 1, 2, 3, 4, 5, 6 |

Final output:

```text
1 2 3 4 5 6
```

## 7. Complexity Analysis

Let N be the total number of nodes and W be the maximum width of the tree.

- Time Complexity: O(N), because every node is inserted and removed exactly once.
- Auxiliary Space Complexity: O(W), for the queue. Worst case O(N).

## 8. Test Cases

### Test Case 1 – Normal tree

```text
          1
         / \
        2   3
       / \   \
      4   5   6
```

Expected: `{1, 2, 3, 4, 5, 6}`

### Test Case 2 – Empty tree

Root = nullptr

Expected: `{}`

### Test Case 3 – Single node

```text
    10
```

Expected: `{10}`

### Test Case 4 – Left-skewed tree

```text
    1
   /
  2
 /
3
```

Expected: `{1, 2, 3}`

### Test Case 5 – Right-skewed tree

```text
1
 \
  2
   \
    3
```

Expected: `{1, 2, 3}`

## 9. Key Takeaways

1. Level order traversal uses BFS.
2. BFS commonly uses a queue.
3. Queue follows FIFO.
4. Process the front node and insert its children.
5. The insertion order controls the order within each level.
6. Unlike DFS traversals, this implementation does not require recursion.

## 10. Connection to Other Traversals

| Traversal | Technique | Order |
|---|---|---|
| Preorder | DFS / Recursion | Root, Left, Right |
| Inorder | DFS / Recursion | Left, Root, Right |
| Postorder | DFS / Recursion | Left, Right, Root |
| Level Order | BFS / Queue | Level by level |