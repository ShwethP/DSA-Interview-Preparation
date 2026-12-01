#include <bits/stdc++.h>
using namespace std;

void printNto1(int n)
{
    if (n < 1)
        return;
    cout << n << endl;
    printNto1(n - 1);
}

int main()
{
    int n = 10;
    printNto1(n);
    return 0;
}