
#include <bits/stdc++.h>
using namespace std;

void combinationSum2(
    int index,
    vector<int> &a,
    int target,
    vector<int> &current,
    vector<vector<int>> &result)
{
    // Base condition: target reached
    if (target == 0)
    {
        result.push_back(current);
        return;
    }

    // Explore all possible candidates from index onwards
    for (int i = index; i < a.size(); i++)
    {
        // Skip duplicate choices at the same recursion level
        if (i > index && a[i] == a[i - 1])
        {
            continue;
        }

        // Since the array is sorted, no later candidate can fit
        if (a[i] > target)
        {
            break;
        }

        // Take the current candidate
        current.push_back(a[i]);

        // Move to i + 1 because reuse is not allowed
        combinationSum2(
            i + 1,
            a,
            target - a[i],
            current,
            result);

        // Backtrack: undo the selection
        current.pop_back();
    }
}

int main()
{
    vector<int> a = {10, 1, 2, 7, 6, 1, 5};
    int target = 8;

    // Sort to group duplicate values together
    sort(a.begin(), a.end());

    vector<int> current;
    vector<vector<int>> result;

    combinationSum2(
        0, a, target, current, result);

    // Print all unique combinations
    for (auto &combination : result)
    {
        cout << "{ ";

        for (int num : combination)
        {
            cout << num << " ";
        }

        cout << "}" << endl;
    }

    return 0;
}
