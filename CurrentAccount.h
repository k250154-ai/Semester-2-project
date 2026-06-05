#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"

class CurrentAccount : public Account {
private:
    double overdraftLimit;
    
public:
    CurrentAccount(int accNum, double initialBalance);
    bool deposit(double amount) override;
    bool withdraw(double amount) override;
};

#endif
