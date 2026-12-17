
#include <iostream>
#include <vector>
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

    // Try every element
    for (int i = 0; i < a.size(); i++)
    {

        // Check if the element is not already used
        if (frequency[i] == 0)
        {

            // Choose the element
            current.push_back(a[i]);
            frequency[i] = 1;

            // Recursive call
            generatePermutations(a, current, frequency, result);

            // Backtracking: undo the choice
            frequency[i] = 0;
            current.pop_back();
        }
    }
}

int main()
{

    vector<int> a = {1, 2, 3};

    vector<int> current;
    vector<int> frequency(a.size(), 0);
    vector<vector<int>> result;

    // Generate permutations
    generatePermutations(a, current, frequency, result);

    // Print all permutations
    cout << "All permutations are:\n";

    for (auto permutation : result)
    {
        for (int element : permutation)
        {
            cout << element << " ";
        }
        cout << endl;
    }

    cout << "\nTotal permutations: " << result.size() << endl;

    return 0;
}
