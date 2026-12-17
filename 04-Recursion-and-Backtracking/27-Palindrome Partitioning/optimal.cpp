
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Check whether a string is a palindrome
bool isPalindrome(string str)
{
    int left = 0;
    int right = str.size() - 1;

    while (left < right)
    {
        if (str[left] != str[right])
        {
            return false;
        }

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
    // Base condition
    if (index == s.size())
    {
        result.push_back(current);
        return;
    }

    // Loop through possible ending positions
    for (int i = index; i < s.size(); i++)
    {

        // Extract substring
        string substring = s.substr(index, i - index + 1);

        // Check whether it is a palindrome
        if (isPalindrome(substring))
        {

            // Choose substring
            current.push_back(substring);

            // Recursive call
            partition(i + 1, s, current, result);

            // Backtrack
            current.pop_back();
        }
    }
}

int main()
{

    string s = "aab";

    vector<string> current;
    vector<vector<string>> result;

    partition(0, s, current, result);

    // Print all palindrome partitions
    cout << "Palindrome partitions:\n";

    for (auto &part : result)
    {
        cout << "[ ";

        for (auto &word : part)
        {
            cout << word << " ";
        }

        cout << "]" << endl;
    }

    cout << "\nTotal partitions: " << result.size() << endl;

    return 0;
}
