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
    // If we have processed every element:
    // Check whether currentSum == target.
    // If yes, print current.
    // Return.

    // Step 2: Include current element
    // Add a[index] to current.
    // Make recursive call with:
    // index + 1
    // currentSum + a[index]

    // Backtrack:
    // Remove the element you just added.

    // Step 3: Exclude current element
    // Make recursive call with:
    // index + 1
    // currentSum unchanged
}

int main()
{
    vector<int> a = {1, 2, 1};
    int index = 0, target = 2, currentSum = 0;
    vector<int> current = {};

    printSubsequencesWithSum(a, index, currentSum, target, current);

    return 0;
}