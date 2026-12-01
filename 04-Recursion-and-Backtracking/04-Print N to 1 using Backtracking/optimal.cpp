#include <bits/stdc++.h>
using namespace std;

void printNto1(int i, int n)
{
    if (i > n)
        return;
    printNto1(i + 1, n);
    cout << i << endl;
}

int main()
{
    int n = 5, i = 1;
    printNto1(i, n);
    return 0;
}