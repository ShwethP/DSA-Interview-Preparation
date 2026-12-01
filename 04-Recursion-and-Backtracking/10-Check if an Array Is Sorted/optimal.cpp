#include <bits/stdc++.h>
using namespace std;

bool isSorted(vector<int> &a, int i)
{
    // Base condition
    if (i == a.size() - 1)
    {
        return true;
    }

    // Check current element with next element
    if (a[i + 1] < a[i])
    {
        return false;
    }

    // Recursive call
    return isSorted(a, i + 1);
}

int main()
{
    vector<int> a = {1, 2, 3, 4, 7, 6};
    int index = 0;
    cout << isSorted(a, index);

    return 0;
}