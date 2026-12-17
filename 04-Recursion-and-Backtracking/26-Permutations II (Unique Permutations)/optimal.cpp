
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void generatePermutations(
    vector<int> &a,
    vector<int> &current,
    vector<int> &frequency,
    vector<vector<int>> &result)
{
    // Base condition
    if (current.size() == a.size())
    {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < a.size(); i++)
    {

        // Skip already-used elements
        if (frequency[i] == 1)
        {
            continue;
        }

        // Skip duplicate choices
        if (i > 0 &&
            a[i] == a[i - 1] &&
            frequency[i - 1] == 0)
        {
            continue;
        }

        // Choose
        current.push_back(a[i]);
        frequency[i] = 1;

        // Recursive call
        generatePermutations(a, current, frequency, result);

        // Backtrack
        frequency[i] = 0;
        current.pop_back();
    }
}

int main()
{

    vector<int> a = {1, 1, 2};

    // Sort the array first
    sort(a.begin(), a.end());

    vector<int> current;
    vector<int> frequency(a.size(), 0);
    vector<vector<int>> result;

    generatePermutations(a, current, frequency, result);

    cout << "Unique permutations:\n";

    for (auto permutation : result)
    {
        for (int element : permutation)
        {
            cout << element << " ";
        }
        cout << endl;
    }

    cout << "\nTotal unique permutations: "
         << result.size() << endl;

    return 0;
}
