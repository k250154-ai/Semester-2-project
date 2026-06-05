#include "CurrentAccount.h"
#include <iostream>

using namespace std;

CurrentAccount::CurrentAccount(int accNum, double initialBalance)
    : Account(accNum, initialBalance, "Current"), overdraftLimit(5000) {
}

bool CurrentAccount::deposit(double amount) {
    if(amount <= 0) {
        cout << "Invalid amount!" << endl;
        return false;
    }
    balance += amount;
    Transaction t(accountNumber, "Deposit", amount);
    addTransaction(t);
    return true;
}

bool CurrentAccount::withdraw(double amount) {
    if(amount <= 0) {
        cout << "Invalid amount!" << endl;
        return false;
    }
    
    if(balance + overdraftLimit < amount) {
        cout << "Insufficient balance even with overdraft limit!" << endl;
        return false;
    }
    
    balance -= amount;
    Transaction t(accountNumber, "Withdraw", amount);
    addTransaction(t);
    return true;
}
