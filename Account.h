#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include <ctime>
#include "Transaction.h"

using namespace std;

class Account {
protected:
    int accountNumber;
    double balance;
    string accountType;
    time_t createdDate;
    vector<Transaction> transactions;
    
public:
    Account(int accNum, double initialBalance, string type);
    virtual ~Account() = default;
    
    virtual bool deposit(double amount) = 0;
    virtual bool withdraw(double amount) = 0;
    
    int getAccountNumber();
    double getBalance();
    string getAccountType();
    vector<Transaction>& getTransactions();
    
    void displayAccount();
    void addTransaction(Transaction t);
};

#endif
