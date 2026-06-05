#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account {
private:
    double minBalance;
    
public:
    SavingsAccount(int accNum, double initialBalance);
    bool deposit(double amount) override;
    bool withdraw(double amount) override;
};

#endif
