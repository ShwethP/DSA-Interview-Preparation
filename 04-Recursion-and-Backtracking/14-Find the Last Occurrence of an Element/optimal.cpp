#include <bits/stdc++.h>
using namespace std;

int lastOccurrence(vector<int> &a, int i, int target)
{
    // Base condition
    if (i == a.size())
    {
        return -1;
    }

    // Recursive call
    int result = lastOccurrence(a, i + 1, target);

    // Check current element while returning
    if (result != -1)
    {
        return result;
    }

    if (a[i] == target)
    {
        return i;
    }

    return -1;
}

int main()
{
    vector<int> a = {2, 4, 6, 4, 8};
    int index = 0, target = 4;
    cout << lastOccurrence(a, index, target);

    return 0;
}