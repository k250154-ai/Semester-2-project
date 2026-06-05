#include "Account.h"
#include <iostream>
#include <iomanip>

using namespace std;

Account::Account(int accNum, double initialBalance, string type)
    : accountNumber(accNum), balance(initialBalance), accountType(type) {
    createdDate = time(0);
}

int Account::getAccountNumber() {
    return accountNumber;
}

double Account::getBalance() {
    return balance;
}

string Account::getAccountType() {
    return accountType;
}

vector<Transaction>& Account::getTransactions() {
    return transactions;
}

void Account::addTransaction(Transaction t) {
    transactions.push_back(t);
}

void Account::displayAccount() {
    cout << "Account #" << accountNumber << " | Type: " << accountType 
         << " | Balance: Rs. " << fixed << setprecision(2) << balance << endl;
}
