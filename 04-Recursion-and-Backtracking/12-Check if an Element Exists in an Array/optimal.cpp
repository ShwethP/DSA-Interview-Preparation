#include <bits/stdc++.h>
using namespace std;

bool searchElement(vector<int> &a, int i, int target)
{
    // Base condition
    if (i == a.size())
    {
        return false;
    }

    // Check current element
    if (a[i] == target)
        return true;

    // Recursive call
    return searchElement(a, i + 1, target);
}

int main()
{
    vector<int> a = {1, 2, 3, 4, 7, 6};
    int index = 0, target = 10;
    cout << searchElement(a, index, target);

    return 0;
}