#include <bits/stdc++.h>
using namespace std;

bool printOneSubsequence(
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
            return true;
        }

        return false;
    }

    // Include current element
    current.push_back(a[index]);

    if (printOneSubsequence(
            a, index + 1, currentSum + a[index],
            target, current))
    {
        return true;
    }

    // Backtrack
    current.pop_back();

    // Exclude current element
    if (printOneSubsequence(
            a, index + 1, currentSum,
            target, current))
    {
        return true;
    }

    return false;
}

int main()
{
    vector<int> a = {1, 2, 1};
    vector<int> current;

    int target = 2;

    printOneSubsequence(a, 0, 0, target, current);

    return 0;
}