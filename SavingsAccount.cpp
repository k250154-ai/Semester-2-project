#include "SavingsAccount.h"
#include <iostream>

using namespace std;

SavingsAccount::SavingsAccount(int accNum, double initialBalance)
    : Account(accNum, initialBalance, "Savings"), minBalance(1000) {
}

bool SavingsAccount::deposit(double amount) {
    if(amount <= 0) {
        cout << "Invalid amount!" << endl;
        return false;
    }
    balance += amount;
    Transaction t(accountNumber, "Deposit", amount);
    addTransaction(t);
    return true;
}

bool SavingsAccount::withdraw(double amount) {
    if(amount <= 0) {
        cout << "Invalid amount!" << endl;
        return false;
    }
    if(balance - amount < minBalance) {
        cout << "Cannot withdraw. Minimum balance must be Rs. 1000" << endl;
        return false;
    }
    balance -= amount;
    Transaction t(accountNumber, "Withdraw", amount);
    addTransaction(t);
    return true;
}
