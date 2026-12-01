#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(string &s, int left, int right)
{
    // If both pointers meet or cross, every character pair has matched. Therefore, the string is a palindrome.
    if (left >= right)
    {
        return true;
    }
    if (s[left] != s[right])
    {
        return false;
    }
    return isPalindrome(s, left + 1, right - 1);
}

int main()
{
    string a = "mone";
    int left = 0, right = a.size() - 1;
    cout << isPalindrome(a, left, right);

    return 0;
}