# Q29 – Letter Combinations of a Phone Number

## 1. Problem Statement

Given a string containing digits from `2` to `9`, return all possible letter combinations that the number could represent.

Each digit maps to letters on a traditional phone keypad.

### Phone keypad mapping

| Digit | Letters |
|---|---|
| 2 | abc |
| 3 | def |
| 4 | ghi |
| 5 | jkl |
| 6 | mno |
| 7 | pqrs |
| 8 | tuv |
| 9 | wxyz |

The combination must contain exactly one letter for every input digit.

### Example

Input:
```cpp
digits = "23";
```

Output:
```cpp
{
    "ad", "ae", "af",
    "bd", "be", "bf",
    "cd", "ce", "cf"
}
```

Explanation:

- Digit 2 gives us `a`, `b`, `c`.
- Digit 3 gives us `d`, `e`, `f`.
- Every letter from the first digit can be combined with every letter from the second digit.

If the input is empty, return an empty result.

---

## 2. Approach: Backtracking

We use:
- `index`: Which digit we are currently processing.
- `digits`: Original input digits.
- `current`: Combination being constructed.
- `result`: Stores all completed combinations.
- `mapping`: Stores the digit-to-letter mapping.

### Main idea

At each recursive level:

1. Look at the current digit.
2. Get all letters mapped to that digit.
3. Loop through those letters.
4. Add one letter to `current`.
5. Recursively process the next digit.
6. Remove the selected letter when recursion returns.

The pattern:

```cpp
current.push_back(letters[i]);

letterCombinations(
    index + 1,
    digits,
    current,
    result,
    mapping
);

current.pop_back();
```

---

## 3. Base Condition

```cpp
if (index == digits.size())
{
    result.push_back(current);
    return;
}
```

Why?

Suppose the input is `"23"`.

- At index 0, we process digit 2.
- At index 1, we process digit 3.
- At index 2, all digits have been processed.

We have constructed a complete combination, so we save it.

The base condition is reached when every input digit has contributed exactly one letter.

---

## 4. Complete C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

void letterCombinations(
    int index,
    string& digits,
    string& current,
    vector<string>& result,
    vector<string>& mapping
)
{
    // Base condition
    if (index == digits.size())
    {
        result.push_back(current);
        return;
    }

    // Get letters mapped to the current digit
    string letters = mapping[digits[index] - '0'];

    // Try every available letter
    for (int i = 0; i < letters.size(); i++)
    {
        current.push_back(letters[i]);

        letterCombinations(
            index + 1,
            digits,
            current,
            result,
            mapping
        );

        current.pop_back();
    }
}

vector<string> solve(string digits)
{
    if (digits.empty())
        return {};

    vector<string> mapping = {
        "",
        "",
        "abc",
        "def",
        "ghi",
        "jkl",
        "mno",
        "pqrs",
        "tuv",
        "wxyz"
    };

    vector<string> result;
    string current;

    letterCombinations(
        0,
        digits,
        current,
        result,
        mapping
    );

    return result;
}

int main()
{
    string digits = "23";

    vector<string> result = solve(digits);

    for (string combination : result)
    {
        cout << combination << endl;
    }

    return 0;
}
```

---

## 5. Understanding `digits[index] - '0'`

This line is important:

```cpp
string letters = mapping[digits[index] - '0'];
```

The input is a string, so `digits[index]` is a character.

For example:

```cpp
digits[index] = '2';
```

But the mapping vector needs an integer index.

Subtracting `'0'` converts the digit character into its integer value:

```cpp
'2' - '0' = 2
'3' - '0' = 3
'7' - '0' = 7
```

Therefore:

```cpp
mapping[digits[index] - '0']
```

accesses the correct mapping.

---

## 6. Dry Run

Input:

```cpp
digits = "23";
```

Initially:

```cpp
index = 0;
current = "";
```

Digit 2 maps to `"abc"`.

### First branch: Choose `a`

```cpp
current = "a";
```

Move to index 1.

Digit 3 maps to `"def"`.

Try each letter:

| Choice | Current combination | Action |
|---|---|---|
| d | ad | Save |
| e | ae | Save |
| f | af | Save |

After each recursive call, `pop_back()` removes the selected letter.

Once all three letters are explored, `a` is also removed.

### Second branch: Choose `b`

The first-level loop continues.

```cpp
current = "b";
```

Explore digit 3:

| Choice | Current combination | Action |
|---|---|---|
| d | bd | Save |
| e | be | Save |
| f | bf | Save |

### Third branch: Choose `c`

```cpp
current = "c";
```

Explore digit 3:

| Choice | Current combination | Action |
|---|---|---|
| d | cd | Save |
| e | ce | Save |
| f | cf | Save |

Final output:

```cpp
{
    "ad", "ae", "af",
    "bd", "be", "bf",
    "cd", "ce", "cf"
}
```

Total combinations:

```text
3 × 3 = 9
```

---

## 7. Complexity Analysis

Let `N` be the number of input digits.

Each digit maps to either 3 or 4 letters.

The maximum number of combinations is:

```text
4^N
```

**Time Complexity:**

```text
O(N × 4^N)
```

Why?

- At most `4^N` combinations are generated.
- Each combination contains N characters.
- Copying each completed combination into the result takes O(N).

**Auxiliary Space Complexity:**

```text
O(N)
```

The recursion depth is N, and the current combination contains at most N characters.

This excludes the output storage.

---

## 8. Test Cases

| # | Input | Expected result |
|---|---|---|
| 1 | `"2"` | `{"a","b","c"}` |
| 2 | `"23"` | `{"ad","ae","af","bd","be","bf","cd","ce","cf"}` |
| 3 | `"7"` | `{"p","q","r","s"}` |
| 4 | `"9"` | `{"w","x","y","z"}` |
| 5 | `"234"` | 27 combinations |
| 6 | `""` | `{}` |

---

## 9. Important Concepts Learned

1. Each recursion level processes exactly one input digit.
2. The loop explores every letter available for that digit.
3. `index + 1` moves to the next digit.
4. `push_back()` chooses a letter.
5. `pop_back()` undoes the choice.
6. The base condition stores a combination after all digits are processed.
7. The total number of combinations is the product of the number of letters available for each digit.

### Connection to previous problems

- Q25 – Permutations: Loop through available choices.
- Q28 – Combination Sum III: Loop through candidates and recurse.
- Q29 – Letter Combinations: Loop through letters mapped to the current digit.

**Key takeaway:** Backtracking is not limited to numbers. We can use the same pattern to construct strings, combinations, permutations, paths, and many other results.