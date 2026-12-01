#include <bits/stdc++.h>
using namespace std;

int sumOffirstN(int n)
{
    if (n == 0)
        return 0;

    return n + sumOffirstN(n - 1);
}

int main()
{
    int N = 0;
    cout << sumOffirstN(N) << endl;
    return 0;
}