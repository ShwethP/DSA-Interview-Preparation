#include <bits/stdc++.h>
using namespace std;

void combinationSum(
    vector<int> &a,
    int index,
    int currentSum,
    int target,
    vector<int> &current)
{
    // Base condition
    if (index == a.size())
    {
        if (currentSum == target)
        {
            for (int num : current)
                cout << num << " ";

            cout << endl;
        }
        return;
    }

    // Take the current element
    if (currentSum + a[index] <= target)
    {
        current.push_back(a[index]);

        // Same index because reuse is allowed
        combinationSum(
            a, index, currentSum + a[index], target, current);

        current.pop_back();
    }

    // Do not take the current element
    combinationSum(
        a, index + 1, currentSum, target, current);
}

int main()
{
    vector<int> a = {2, 3, 5};
    int index = 0, target = 8, currentSum = 0;
    vector<int> current = {};

    combinationSum(a, index, currentSum, target, current);

    return 0;
}