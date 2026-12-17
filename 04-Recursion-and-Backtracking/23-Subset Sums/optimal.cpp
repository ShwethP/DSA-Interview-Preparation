#include <bits/stdc++.h>
using namespace std;

void subsetSums(
    int index,
    vector<int> &a,
    int currentSum,
    vector<int> &result)
{
    // Base condition: all elements have been considered
    if (index == a.size())
    {
        result.push_back(currentSum);
        return;
    }

    // Include current element
    subsetSums(
        index + 1,
        a,
        currentSum + a[index],
        result);

    // Exclude current element
    subsetSums(
        index + 1,
        a,
        currentSum,
        result);
}

int main()
{
    vector<int> a = {2, 3};
    vector<int> result;

    subsetSums(0, a, 0, result);

    for (int sum : result)
    {
        cout << sum << " ";
    }

    return 0;
}