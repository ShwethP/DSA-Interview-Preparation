#include <bits/stdc++.h>
using namespace std;

void printSubsequences(string &s, int index, string current)
{
    // Base condition
    if (index == s.length())
    {
        cout << current << endl;
        return; /// stops the recursion once reaching end
    }

    // Include current character
    printSubsequences(s, index + 1, current + s[index]);

    // Exclude current character
    printSubsequences(s, index + 1, current);
}

int main()
{
    string a = "abc";
    int index = 0;
    string current = "";
    printSubsequences(a, index, current);

    return 0;
}