#include <bits/stdc++.h>
using namespace std;

void printSubsequencesWithSum(
    vector<int> &a,
    int index,
    int currentSum,
    int target,
    vector<int> &current)
{
    // Step 1: Base condition
    if (index == a.size())
    {
        // If we have processed every element:

        // Check whether currentSum == target.
        if (currentSum == target)
        { // If yes, print current.
            for (int num : current)
            {
                cout << num << " ";
            }
            cout << endl;
        }
        return;

        // Return.
    }

    // Step 2: Include current element
    // Add a[index] to current.
    current.push_back(a[index]);
    // Make recursive call with:
    printSubsequencesWithSum(a, index + 1, currentSum + a[index], target, current);
    // index + 1
    // currentSum + a[index]

    // Backtrack:
    // Remove the element you just added.
    // we dind do this step previous question even that was a subsequence cause we passes that by value to explore the exclude branch we need to remove the last element we pushed in include backtracking step cause we have passed the array here by reference
    current.pop_back();

    // Step 3: Exclude current element
    // Make recursive call with:
    printSubsequencesWithSum(a, index + 1, currentSum, target, current);
    // index + 1
    // currentSum unchanged
}

int main()
{
    vector<int> a = {10, 1, 2, 7, 6, 1, 5};
    int index = 0, target = 8, currentSum = 0;
    vector<int> current = {};

    printSubsequencesWithSum(a, index, currentSum, target, current);

    return 0;
}