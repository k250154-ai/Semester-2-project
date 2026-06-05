#ifndef BANK_H
#define BANK_H

#include <vector>
#include <string>
#include "Account.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include "Customer.h"

using namespace std;

class Bank {
private:
    vector<Account*> accounts;
    vector<Customer> customers;
    int nextAccountNumber;
    int nextCustomerId;
    
    Account* findAccount(int accNum);
    
public:
    Bank();
    ~Bank();
    
    int createAccount(string name, string phone, string email, string accountType, double initialBalance);
    bool depositMoney(int accNum, double amount);
    bool withdrawMoney(int accNum, double amount);
    bool transferMoney(int fromAcc, int toAcc, double amount);
    
    void showAccountDetails(int accNum);
    void showTransactionHistory(int accNum);
    void displayAllAccounts();
    
    void saveToFile();
    void loadFromFile();
};

#endif
