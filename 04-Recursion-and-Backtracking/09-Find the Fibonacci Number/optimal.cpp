#include <bits/stdc++.h>
using namespace std;

int fibonacci(int n)
{

    // two base condtitions
    if (n == 0)
        return 0;

    if (n == 1)
        return 1;

    return fibonacci(n - 1) + fibonacci(n - 2);
    // Your logic
}

int main()
{
    int N = 7;
    cout << fibonacci(N) << endl;
    return 0;
}