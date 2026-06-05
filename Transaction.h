#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

using namespace std;

class Transaction {
private:
    int accountNumber;
    string transactionType;
    double amount;
    time_t timestamp;
    
public:
    Transaction(int accNum, string type, double amt);
    
    int getAccountNumber();
    string getType();
    double getAmount();
    time_t getTimestamp();
    
    void displayTransaction();
};

#endif
