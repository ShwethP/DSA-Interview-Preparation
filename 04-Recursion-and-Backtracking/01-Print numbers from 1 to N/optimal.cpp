#include <bits/stdc++.h>
using namespace std;

void print1toN(int i, int n)
{
    if (i > n)
        return;
    cout << i << endl;
    print1toN(i + 1, n);
}

int main()
{
    int n = 10, i = 1;
    print1toN(i, n);
    return 0;
}