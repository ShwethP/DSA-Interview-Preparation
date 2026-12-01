#include <bits/stdc++.h>
using namespace std;

int arraySum(vector<int> &a, int i)
{

    // Base condition
    if (i == a.size())
    {
        return 0;
    }

    // Recursive logic
    return arraySum(a, i + 1) + a[i];
}

int main()
{
    vector<int> a = {1, 2, 3, 4, 5};
    int index = 0;
    cout << arraySum(a, index);

    return 0;
}