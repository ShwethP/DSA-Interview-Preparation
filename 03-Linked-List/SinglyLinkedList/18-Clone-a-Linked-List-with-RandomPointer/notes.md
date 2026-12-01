# Q18 – Clone Linked List with Random Pointer

## Problem
Create a deep copy of a linked list where each node has:
- `data`
- `next`
- `random`

The copied list must have completely new nodes and preserve both pointer relationships.

## Approach 1: Hash Map

Use:

```cpp
unordered_map<Node*, Node*> copied;
```

### Pass 1
Create a copy of every original node and store the mapping:

`Original node address → Copied node address`

### Pass 2
Connect the copied pointers:

```cpp
copied[temp]->next = copied[temp->next];
copied[temp]->random = copied[temp->random];
```

Complexity:
- Time: O(N)
- Auxiliary space: O(N)

## Approach 2: Interweaving (Optimal)

### Step 1: Insert copied nodes
For every original node, insert its copy immediately after it.

Original:
`A → B → C`

Modified:
`A → A' → B → B' → C → C'`

Code:
```cpp
Node* copy = new Node(curr->val);
copy->next = curr->next;
curr->next = copy;
curr = copy->next;
```

### Step 2: Assign random pointers

```cpp
curr->next->random = curr->random->next;
```

Why?
- `curr->next` is the copied current node.
- `curr->random` is the original random target.
- `curr->random->next` is the copied random target.

Move to the next original node:

```cpp
curr = curr->next->next;
```

### Step 3: Separate the lists

Extract copied nodes while restoring the original list.

For every original node:
- Save its copied node.
- Restore the original node's next pointer.
- Connect the copied node to the next copied node.

## Complexity
- Time: O(N), three traversals.
- Auxiliary space: O(1).
- Output space: O(N), for cloned nodes.

## Important interview points
1. Deep copy means no copied pointer should reference an original node.
2. Random pointers can point forward, backward, to themselves, or nullptr.
3. Interweaving temporarily modifies the original list.
4. Always restore the original list.
5. Hash Map is simpler; interweaving is more space-efficient.