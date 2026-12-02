#include <bits/stdc++.h>
using namespace std;

int countSubsequencesWithSum(
    vector<int> &a,
    int index,
    int currentSum,
    int target)
{
    // Step 1: Base condition
    if (index == a.size())
    {
        // If currentSum == target, return 1.
        if (currentSum == target)
            return 1;
        // Otherwise, return 0.
        else
            return 0;
    }

    // Step 2: Include current element
    int include = countSubsequencesWithSum(
        a,
        index + 1,
        currentSum + a[index],
        target);

    // Step 3: Exclude current element
    int exclude = countSubsequencesWithSum(
        a,
        index + 1,
        currentSum,
        target);

    // Step 4: Return the total count
    return include + exclude;
}

int main()
{
    vector<int> a = {1, 2, 1};

    int target = 2;

    cout << countSubsequencesWithSum(a, 0, 0, target);

    return 0;
}