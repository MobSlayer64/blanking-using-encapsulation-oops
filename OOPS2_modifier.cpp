#include <iostream>
#include <string>
#include <vector>

using namespace std;

class BankAccount
{
private:
    double balance;
    string accountNumber;
    string password;

protected:
    void logTransaction(string msg)
    {
        cout << "Transaction Log: " << msg << endl;
    }

public:
    BankAccount(string accNum, string pwd, double initialBalance = 0.0)
    {
        accountNumber = accNum;
        password = pwd;
        balance = initialBalance;
    }

    void deposit(double amount)
    {
        if (amount > 0)
        {
            balance += amount;
            logTransaction("Deposited " + to_string(amount) + ". New balance: " + to_string(balance));
        }
        else
        {
            cout << "Invalid deposit amount." << endl;
        }
    }

    void withdraw(double amount)
    {
        if (amount > 0 && amount <= balance)
        {
            balance -= amount;
            logTransaction("Withdrew " + to_string(amount) + ". New balance: " + to_string(balance));
        }
        else
        {
            cout << "Invalid withdrawal amount or insufficient funds." << endl;
        }
    }

    double getBalance() const
    {
        return balance;
    }

    string getAccountNumber() const
    {
        return accountNumber;
    }

    bool validatePassword(string pwd) const
    {
        return password == pwd;
    }
};

int main()
{
    // Create 5 pre-coded accounts
    vector<BankAccount> accounts;
    accounts.push_back(BankAccount("123456789", "pass1", 1000.0));
    accounts.push_back(BankAccount("987654321", "pass2", 2000.0));
    accounts.push_back(BankAccount("111111111", "pass3", 1500.0));
    accounts.push_back(BankAccount("222222222", "pass4", 3000.0));
    accounts.push_back(BankAccount("333333333", "pass5", 2500.0));

    string enteredAccNum;
    int choice;
    double amount;
    string pwd;

    while (true)
    {
        cout << "Enter Account Number: ";
        cin >> enteredAccNum;

        // Find the account
        BankAccount* currentAccount = nullptr;
        for (auto& acc : accounts)
        {
            if (acc.getAccountNumber() == enteredAccNum)
            {
                currentAccount = &acc;
                break;
            }
        }

        if (!currentAccount)
        {
            cout << "Incorrect account number!" << endl;
            continue;
        }

        cout << "Welcome! Initial Balance: $" << currentAccount->getBalance() << endl;

        while (choice != 5)
        {
            cout << "Bank Account Menu:\n1. Deposit\n2. Withdraw\n3. Check Balance\n4. Exit to Account Selection\n5. Exit Program\nChoice: ";
            cin >> choice;

            switch (choice)
            {
            case 1:
                cout << "Enter deposit amount: ";
                cin >> amount;
                currentAccount->deposit(amount);
                break;
            case 2:
                cout << "Enter password: ";
                cin >> pwd;
                if (currentAccount->validatePassword(pwd))
                {
                    cout << "Enter withdrawal amount: ";
                    cin >> amount;
                    currentAccount->withdraw(amount);
                }
                else
                {
                    cout << "Incorrect password!" << endl;
                }
                break;
            case 3:
                cout << "Current Balance: $" << currentAccount->getBalance() << endl;
                break;
            case 4:
                cout << "Exiting to account selection..." << endl;
                break;
            case 5:
                cout << "Exiting program...[]~(￣▽￣)~" << endl;
                return 0;
            default:
                cout << "Invalid choice!" << endl;
                break;
            }

        }
    }

    return 0;
}
