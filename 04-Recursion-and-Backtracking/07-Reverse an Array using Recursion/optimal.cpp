#include <bits/stdc++.h>
using namespace std;

void reverseArray(vector<int> &a, int left, int right)
{
    // Your logic
    if (left >= right)
    {
        return;
    }
    swap(a[left], a[right]);
    reverseArray(a, left + 1, right - 1);
}

int main()
{
    vector<int> a = {1, 2, 3, 4, 5, 6};
    int left = 0, right = a.size() - 1;
    reverseArray(a, left, right);
    for (int num : a)
    {
        cout << num << " ";
    }

    return 0;
}