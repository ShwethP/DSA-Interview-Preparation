
#include <iostream>
#include <vector>
#include <string>
using namespace std;

void letterCombinations(
    int index,
    string &digits,
    string &current,
    vector<string> &result,
    vector<string> &mapping)
{
    // Base condition
    if (index == digits.size())
    {
        result.push_back(current);
        return;
    }

    // Get letters for the current digit
    string letters = mapping[digits[index] - '0'];

    // Try every letter
    for (int i = 0; i < letters.size(); i++)
    {

        // Choose a letter
        current.push_back(letters[i]);

        // Recursive call for the next digit
        letterCombinations(
            index + 1,
            digits,
            current,
            result,
            mapping);

        // Backtrack
        current.pop_back();
    }
}

int main()
{

    string digits = "33";

    // Handle empty input
    if (digits.empty())
    {
        cout << "No combinations" << endl;
        return 0;
    }

    vector<string> mapping = {
        "",     // 0
        "",     // 1
        "abc",  // 2
        "def",  // 3
        "ghi",  // 4
        "jkl",  // 5
        "mno",  // 6
        "pqrs", // 7
        "tuv",  // 8
        "wxyz"  // 9
    };

    string current;
    vector<string> result;
    if (digits.empty())
        return {};
    letterCombinations(
        0,
        digits,
        current,
        result,
        mapping);

    // Print all combinations
    cout << "Letter combinations:\n";

    for (string combination : result)
    {
        cout << combination << endl;
    }

    cout << "\nTotal combinations: "
         << result.size() << endl;

    return 0;
}
