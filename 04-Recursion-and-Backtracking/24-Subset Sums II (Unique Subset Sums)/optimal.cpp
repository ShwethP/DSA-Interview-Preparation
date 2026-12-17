#include <bits/stdc++.h>
using namespace std;

void findSubsets(
    int index,
    vector<int> &a,
    vector<int> &current,
    vector<vector<int>> &result)
{
    // Store the current subset
    result.push_back(current);

    for (int i = index; i < a.size(); i++)
    {
        // Skip duplicate elements at the same recursion level
        if (i > index && a[i] == a[i - 1])
            continue;

        // Include current element
        current.push_back(a[i]);

        // Explore remaining elements
        findSubsets(i + 1, a, current, result);

        // Undo the choice
        current.pop_back();
    }
}

int main()
{
    vector<int> a = {1, 2, 2};
    vector<int> current;
    vector<vector<int>> result;

    sort(a.begin(), a.end());

    findSubsets(0, a, current, result);

    for (auto &subset : result)
    {
        cout << "{ ";
        for (int num : subset)
            cout << num << " ";
        cout << "}" << endl;
    }

    return 0;
}