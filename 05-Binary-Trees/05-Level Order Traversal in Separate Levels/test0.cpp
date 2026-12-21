#include <iostream>
using namespace std;

class BankAccount
{
private:
    int balance;

public:
    BankAccount()
    {
        balance = 10000;
    }

    void deposit(int amount)
    {
        if (amount > 0)
        {
            balance += amount;
        }
    }

    void withdraw(int amount)
    {
        if (amount > 0 && amount <= balance)
        {
            balance -= amount;
        }
        else
        {
            cout << "Invalid withdrawal" << endl;
        }
    }

    int getBalance()
    {
        return balance;
    }
};

int main()
{
    BankAccount account;

    account.deposit(5000);
    account.withdraw(2000);

    cout << "Balance: " << account.getBalance();

    return 0;
}