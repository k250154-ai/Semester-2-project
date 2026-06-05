#include "Transaction.h"
#include <iostream>
#include <iomanip>

using namespace std;

Transaction::Transaction(int accNum, string type, double amt)
    : accountNumber(accNum), transactionType(type), amount(amt) {
    timestamp = time(0);
}

int Transaction::getAccountNumber() {
    return accountNumber;
}

string Transaction::getType() {
    return transactionType;
}

double Transaction::getAmount() {
    return amount;
}

time_t Transaction::getTimestamp() {
    return timestamp;
}

void Transaction::displayTransaction() {
    cout << "  " << transactionType << " | Amount: Rs. " << fixed << setprecision(2) 
         << amount << " | Time: " << ctime(&timestamp);
}
