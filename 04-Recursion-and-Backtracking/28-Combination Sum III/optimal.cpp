
#include <iostream>
#include <vector>
using namespace std;

void combinationSum3(
    int start,
    int k,
    int target,
    vector<int> &current,
    vector<vector<int>> &result)
{
    // Base condition
    if (current.size() == k)
    {
        if (target == 0)
        {
            result.push_back(current);
        }
        return;
    }

    // Try numbers from start to 9
    for (int i = start; i <= 9; i++)
    {

        // Pruning: no need to try numbers greater than target
        if (i > target)
        {
            break;
        }

        // Choose
        current.push_back(i);

        // Recursive call: i + 1 prevents reusing the same number
        combinationSum3(
            i + 1,
            k,
            target - i,
            current,
            result);

        // Backtrack
        current.pop_back();
    }
}

int main()
{

    int k = 3;
    int n = 7;

    vector<int> current;
    vector<vector<int>> result;

    combinationSum3(1, k, n, current, result);

    cout << "Valid combinations:\n";

    for (auto &combination : result)
    {
        cout << "[ ";

        for (int num : combination)
        {
            cout << num << " ";
        }

        cout << "]\n";
    }

    cout << "\nTotal combinations: " << result.size() << endl;

    return 0;
}
