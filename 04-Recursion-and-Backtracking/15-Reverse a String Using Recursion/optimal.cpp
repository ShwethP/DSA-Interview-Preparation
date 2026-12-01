#include <bits/stdc++.h>
using namespace std;

void reverseString(string &s, int left, int right)
{
    // Base condition
    if (left >= right)
    {
        return;
    }

    // Swap characters
    swap(s[left], s[right]);

    // Recursive call
    reverseString(s, left + 1, right - 1);
}

int main()
{
    string a = "hello";
    int left = 0, right = a.size() - 1;
    cout << a << endl;
    reverseString(a, left, right);
    cout << a;

    return 0;
}