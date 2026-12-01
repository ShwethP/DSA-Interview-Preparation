#include <bits/stdc++.h>
using namespace std;

int firstOccurrence(vector<int> &a, int i, int target)
{
    // Base condition
    if (i == a.size())
    {
        return -1;
    }

    // Check current element
    if (a[i] == target)
    {
        return i;
    }

    // Recursive call
    return firstOccurrence(a, i + 1, target);
}

int main()
{
    vector<int> a = {1, 2, 3, 4, 7, 6};
    int index = 0, target = 7;
    cout << firstOccurrence(a, index, target);

    return 0;
}