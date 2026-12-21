# Q05 – Level Order Traversal in Separate Levels

## 1. Problem Statement

Given the root of a binary tree, return the values level by level.

Unlike ordinary level order traversal, which returns a single vector, this problem requires a 2D vector.

Example:

```text
          1
         / \
        2   3
       / \   \
      4   5   6
```

Expected output:

```cpp
{
    {1},
    {2, 3},
    {4, 5, 6}
}
```

## 2. Approach – BFS using Queue

We use the same BFS approach from Q04, but introduce one additional concept: tracking the number of nodes at the current level.

### Step 1: Initialize the queue

```cpp
queue<Node*> q;
q.push(root);
```

### Step 2: Start processing while the queue is not empty

```cpp
while (!q.empty())
```

### Step 3: Capture the current level size

```cpp
int size = q.size();
```

This is the most important step.

The queue contains all nodes that need to be processed at the current level.

We capture its size before inserting their children.

### Step 4: Create a vector for the current level

```cpp
vector<int> level;
```

### Step 5: Process exactly `size` nodes

```cpp
for (int i = 0; i < size; i++)
```

For each node:
1. Read the front node.
2. Remove it from the queue.
3. Add its data to the current level vector.
4. Insert its left child if available.
5. Insert its right child if available.

### Step 6: Store the completed level

```cpp
result.push_back(level);
```

After the loop finishes, every node from the current level has been processed.

The queue now contains the next level.

## 3. Complete C++ Code

```cpp
vector<vector<int>> levelOrder(Node *root)
{
    vector<vector<int>> result;

    if (root == nullptr)
        return result;

    queue<Node *> q;
    q.push(root);

    while (!q.empty())
    {
        int size = q.size();
        vector<int> level;

        for (int i = 0; i < size; i++)
        {
            Node *temp = q.front();
            q.pop();

            level.push_back(temp->data);

            if (temp->left != nullptr)
                q.push(temp->left);

            if (temp->right != nullptr)
                q.push(temp->right);
        }

        result.push_back(level);
    }

    return result;
}
```

## 4. Dry Run

For the example tree:

```text
          1
         / \
        2   3
       / \   \
      4   5   6
```

| Level | Initial queue | Captured size | Current level |
|---|---|---:|---|
| 0 | 1 | 1 | {1} |
| 1 | 2, 3 | 2 | {2, 3} |
| 2 | 4, 5, 6 | 3 | {4, 5, 6} |

Final result:

```cpp
{
    {1},
    {2, 3},
    {4, 5, 6}
}
```

## 5. Why do we capture size before the loop?

Consider:

```cpp
for (int i = 0; i < q.size(); i++)
```

This is incorrect for level separation because `q.size()` changes while processing:

- `q.pop()` decreases the queue size.
- Pushing children increases the queue size.

The loop condition would therefore change during execution.

Instead:

```cpp
int size = q.size();

for (int i = 0; i < size; i++)
```

The captured size remains fixed for that level.

This guarantees that we process only the nodes belonging to the current level.

## 6. Complexity Analysis

Let N be the total number of nodes and W be the maximum width.

- Time Complexity: O(N), because every node is processed once.
- Auxiliary Space Complexity: O(W), for the queue.
- Result Space Complexity: O(N), because all node values are stored in the result.

## 7. Test Cases

### Test Case 1 – Normal tree

```text
          1
         / \
        2   3
       / \   \
      4   5   6
```

Expected:

```cpp
{{1}, {2, 3}, {4, 5, 6}}
```

### Test Case 2 – Empty tree

Root = nullptr

Expected:

```cpp
{}
```

### Test Case 3 – Single node

```text
10
```

Expected:

```cpp
{{10}}
```

### Test Case 4 – Left-skewed tree

```text
    1
   /
  2
 /
3
```

Expected:

```cpp
{{1}, {2}, {3}}
```

### Test Case 5 – Right-skewed tree

```text
1
 \
  2
   \
    3
```

Expected:

```cpp
{{1}, {2}, {3}}
```

## 8. Key Takeaways

1. Level order traversal uses BFS and a queue.
2. `q.size()` captures the number of nodes at the current level.
3. The captured size must remain fixed during that level's processing.
4. A separate vector stores the values of each level.
5. The completed level is inserted into the final 2D vector.
6. Every node is processed exactly once.