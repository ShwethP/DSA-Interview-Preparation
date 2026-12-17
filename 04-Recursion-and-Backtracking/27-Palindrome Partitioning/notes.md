
# Q27 – Palindrome Partitioning

## Problem Statement

Given a string `s`, partition it such that every substring in the partition is a palindrome.

Return all possible valid palindrome partitions.

A palindrome reads the same forward and backward.

Example:

Input:

```cpp
s = "aab";
```

Output:

```text
[
    ["a", "a", "b"],
    ["aa", "b"]
]
```

Explanation:

- `"a" | "a" | "b"` is valid because all three substrings are palindromes.
- `"aa" | "b"` is valid because both substrings are palindromes.
- `"a" | "ab"` is invalid because `"ab"` is not a palindrome.

## 1. Approach – Loop + Recursion + Backtracking

We generate different ways of partitioning the string.

At every recursive call:

1. We have a starting index.
2. We try different ending positions using a loop.
3. We extract the substring between the starting and ending positions.
4. We check whether the substring is a palindrome.
5. If valid, we add it to the current partition.
6. Recursively process the remaining string.
7. Backtrack by removing the selected substring.

## 2. Parameters

```cpp
void partition(
    int index,
    string &s,
    vector<string> &current,
    vector<vector<string>> &result)
```

- `index`: Starting position of the next substring.
- `s`: Original input string.
- `current`: Stores the current valid partition.
- `result`: Stores all completed partitions.

## 3. Palindrome Checking Function

```cpp
bool isPalindrome(const string &str)
{
    int left = 0;
    int right = str.size() - 1;

    while (left < right)
    {
        if (str[left] != str[right])
            return false;

        left++;
        right--;
    }

    return true;
}
```

We compare characters from both ends.

If any pair differs, return false.

If all pairs match, return true.

Time complexity: O(N) for a string of length N.

## 4. Base Condition

```cpp
if (index == s.size())
{
    result.push_back(current);
    return;
}
```

When index reaches the string length, every character has been included in a selected substring.

Therefore, we have completed one valid partition.

We copy the current partition into the result and return.

## 5. Loop Through Possible Ending Positions

```cpp
for (int i = index; i < s.size(); i++)
```

We keep the starting index fixed and try different ending positions.

Example:

```text
s = "aab"
index = 0
```

Possible substrings:

| i | Substring |
|---|---|
| 0 | "a" |
| 1 | "aa" |
| 2 | "aab" |

We only proceed with substrings that are palindromes.

## 6. Extract the Substring

```cpp
string substring = s.substr(index, i - index + 1);
```

Remember:

`substr(start, length)`

The second argument is the length, not the ending index.

Example:

```cpp
s = "aab";

s.substr(0, 1); // "a"
s.substr(0, 2); // "aa"
s.substr(0, 3); // "aab"
```

## 7. Check and Choose

```cpp
if (isPalindrome(substring))
{
    current.push_back(substring);
```

Only palindrome substrings are allowed in our partition.

If the substring is valid, add it to `current`.

## 8. Recursive Call

```cpp
partition(i + 1, s, current, result);
```

The next partition must start immediately after the selected substring.

If we selected characters from index 0 to index 1, the next starting index is 2.

We use `i + 1` because `i` represents the ending position of the selected substring.

## 9. Backtracking

```cpp
current.pop_back();
```

After exploring all possible partitions starting with the selected substring, remove it.

This restores the previous state so the loop can try another substring.

The pattern is:

1. Choose a substring.
2. Explore recursively.
3. Undo the choice.
4. Try the next possible substring.

## 10. Complete Code

```cpp
bool isPalindrome(const string &str)
{
    int left = 0;
    int right = str.size() - 1;

    while (left < right)
    {
        if (str[left] != str[right])
            return false;

        left++;
        right--;
    }

    return true;
}

void partition(
    int index,
    string &s,
    vector<string> &current,
    vector<vector<string>> &result)
{
    if (index == s.size())
    {
        result.push_back(current);
        return;
    }

    for (int i = index; i < s.size(); i++)
    {
        string substring = s.substr(index, i - index + 1);

        if (isPalindrome(substring))
        {
            current.push_back(substring);

            partition(i + 1, s, current, result);

            current.pop_back();
        }
    }
}
```

Call:

```cpp
string s = "aab";

vector<string> current;
vector<vector<string>> result;

partition(0, s, current, result);
```

## 11. Dry Run

Input: `"aab"`

Initial:

```text
index = 0
current = {}
```

First choose `"a"`:

```text
current = {"a"}
index = 1
```

Then choose another `"a"`:

```text
current = {"a", "a"}
index = 2
```

Choose `"b"`:

```text
current = {"a", "a", "b"}
index = 3
```

Base condition reached. Store the partition.

Backtrack.

Now choose `"aa"` from the original starting position:

```text
current = {"aa"}
index = 2
```

Choose `"b"`:

```text
current = {"aa", "b"}
index = 3
```

Store the second partition.

Final output:

```text
["a", "a", "b"]
["aa", "b"]
```

## 12. Complexity

For N characters:

- Worst-case partition choices: O(2^N).
- Palindrome checking and substring construction add up to O(N) per explored choice.
- A safe worst-case time bound is O(N × 2^N).
- Auxiliary recursion and current partition space: O(N).
- Result space: Exponential, depending on the number and size of valid partitions.

## 13. Test Cases

| Input | Expected number of partitions |
|---|---:|
| `"aab"` | 2 |
| `"a"` | 1 |
| `"aba"` | 2 |
| `"abba"` | 3 |
| `"abc"` | 1 |
| `"aaa"` | 4 |
| `"racecar"` | 4 |
| `""` | 1 (empty partition) |

For `"aaa"`:

```text
["a", "a", "a"]
["aa", "a"]
["a", "aa"]
["aaa"]
```

For `"abba"`:

```text
["a", "b", "b", "a"]
["a", "bb", "a"]
["abba"]
```

## Key Learnings

- Loop + recursion explores different substring choices.
- The starting index tells us where the next substring begins.
- The loop chooses the ending position.
- `substr(start, length)` extracts a substring.
- Only palindrome substrings are accepted.
- `i + 1` moves to the character after the selected substring.
- `push_back()` makes a choice.
- Recursive call explores the choice.
- `pop_back()` undoes the choice.
- Reaching the end of the string means one complete valid partition.
