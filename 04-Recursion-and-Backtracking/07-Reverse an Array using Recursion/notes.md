# Recursion Q07 – Reverse an Array Using Recursion

### Problem
Reverse an array in place using recursion without loops or an additional array.

### Code
```cpp
void reverseArray(vector<int>& a, int left, int right)
{
    if (left >= right)
        return;

    swap(a[left], a[right]);

    reverseArray(a, left + 1, right - 1);
}
```

### Example
Input: `[1, 2, 3, 4, 5, 6]`

Output: `[6, 5, 4, 3, 2, 1]`

### Approach
1. Initialize left = 0 and right = array size - 1.
2. Swap the elements at left and right.
3. Move left forward by 1.
4. Move right backward by 1.
5. Repeat recursively until left >= right.

### Base Condition
`if (left >= right) return;`

When the pointers meet or cross, the array is completely reversed.

### Complexity
- Time: O(N)
- Auxiliary Space: O(N), due to recursion stack.

### Key Learning
This problem combines the Two Pointer technique with Recursion.

Instead of using a loop to move the pointers inward, recursive calls perform the same operation.