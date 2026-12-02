#include <bits/stdc++.h>
using namespace std;

bool subsequenceSumExists(
    vector<int> &a,
    int index,
    int currentSum,
    int target)
{
    // Step 1: Base condition
    if (index == a.size())
    {
        return currentSum == target;
    }
    // If all elements are processed:
    // return currentSum == target;

    // Step 2: Include current element
    bool include = subsequenceSumExists(
        a, index + 1,
        currentSum + a[index],
        target);

    // Step 3: Exclude current element
    bool exclude = subsequenceSumExists(
        a, index + 1,
        currentSum,
        target);

    // Step 4: Return whether either branch succeeds
    return include || exclude;
}

int main()
{
    vector<int> a = {1, 2, 1};

    int target = 6;

    cout << subsequenceSumExists(a, 0, 0, target);

    return 0;
}