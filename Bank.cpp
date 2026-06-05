#include "Bank.h"
#include <iostream>
#include <iomanip>
#include <fstream>

using namespace std;

Bank::Bank() : nextAccountNumber(1001), nextCustomerId(101) {
}

Bank::~Bank() {
    for(auto acc : accounts) {
        delete acc;
    }
}

Account* Bank::findAccount(int accNum) {
    for(auto acc : accounts) {
        if(acc->getAccountNumber() == accNum) {
            return acc;
        }
    }
    return nullptr;
}

int Bank::createAccount(string name, string phone, string email, string accountType, double initialBalance) {
    if(initialBalance < 0) {
        cout << "Initial balance cannot be negative!" << endl;
        return -1;
    }
    
    Customer cust(nextCustomerId++, name, phone, email);
    customers.push_back(cust);
    
    int accNum = nextAccountNumber++;
    Account* newAccount;
    
    if(accountType == "Savings") {
        newAccount = new SavingsAccount(accNum, initialBalance);
    } else if(accountType == "Current") {
        newAccount = new CurrentAccount(accNum, initialBalance);
    } else {
        cout << "Invalid account type!" << endl;
        return -1;
    }
    
    accounts.push_back(newAccount);
    return accNum;
}

bool Bank::depositMoney(int accNum, double amount) {
    Account* acc = findAccount(accNum);
    if(acc == nullptr) {
        cout << "Account not found!" << endl;
        return false;
    }
    
    return acc->deposit(amount);
}

bool Bank::withdrawMoney(int accNum, double amount) {
    Account* acc = findAccount(accNum);
    if(acc == nullptr) {
        cout << "Account not found!" << endl;
        return false;
    }
    
    return acc->withdraw(amount);
}

bool Bank::transferMoney(int fromAcc, int toAcc, double amount) {
    Account* from = findAccount(fromAcc);
    Account* to = findAccount(toAcc);
    
    if(from == nullptr || to == nullptr) {
        cout << "One or both accounts not found!" << endl;
        return false;
    }
    
    if(amount <= 0) {
        cout << "Invalid amount!" << endl;
        return false;
    }
    
    if(!from->withdraw(amount)) {
        return false;
    }
    
    if(!to->deposit(amount)) {
        from->deposit(amount);
        return false;
    }
    
    return true;
}

void Bank::showAccountDetails(int accNum) {
    Account* acc = findAccount(accNum);
    if(acc == nullptr) {
        cout << "Account not found!" << endl;
        return;
    }
    
    cout << "\n";
    cout << "=============================" << endl;
    cout << "     ACCOUNT DETAILS" << endl;
    cout << "=============================" << endl;
    acc->displayAccount();
    cout << "=============================" << endl;
}

void Bank::showTransactionHistory(int accNum) {
    Account* acc = findAccount(accNum);
    if(acc == nullptr) {
        cout << "Account not found!" << endl;
        return;
    }
    
    vector<Transaction>& trans = acc->getTransactions();
    
    cout << "\n";
    cout << "=============================" << endl;
    cout << " TRANSACTION HISTORY - Acc#" << accNum << endl;
    cout << "=============================" << endl;
    
    if(trans.empty()) {
        cout << "No transactions yet." << endl;
    } else {
        for(auto t : trans) {
            t.displayTransaction();
        }
    }
    cout << "=============================" << endl;
}

void Bank::displayAllAccounts() {
    cout << "\n";
    cout << "=============================" << endl;
    cout << "     ALL ACCOUNTS" << endl;
    cout << "=============================" << endl;
    
    if(accounts.empty()) {
        cout << "No accounts found." << endl;
    } else {
        for(auto acc : accounts) {
            acc->displayAccount();
        }
    }
    cout << "=============================" << endl;
}

void Bank::saveToFile() {
    ofstream file("accounts.txt");
    
    if(!file.is_open()) {
        cout << "Error: Could not save data!" << endl;
        return;
    }
    
    file << accounts.size() << endl;
    file << nextAccountNumber << endl;
    file << nextCustomerId << endl;
    
    for(int i = 0; i < accounts.size(); i++) {
        Account* acc = accounts[i];
        
        file << acc->getAccountNumber() << "|";
        file << acc->getAccountType() << "|";
        file << fixed << setprecision(2) << acc->getBalance() << "|";
        
        if(i < customers.size()) {
            Customer& cust = customers[i];
            file << cust.getCustomerId() << "|";
            file << cust.getName() << "|";
            file << cust.getPhone() << "|";
            file << cust.getEmail() << endl;
        }
    }
    
    file.close();
}

void Bank::loadFromFile() {
    ifstream file("accounts.txt");
    
    if(!file.is_open()) {
        return;
    }
    
    int accountCount;
    file >> accountCount >> nextAccountNumber >> nextCustomerId;
    file.ignore();
    
    for(int i = 0; i < accountCount; i++) {
        string line;
        getline(file, line);
        
        if(line.empty()) continue;
        
        int accNum, custId;
        double balance;
        string type, name, phone, email;
        
        int pos1 = line.find('|');
        int pos2 = line.find('|', pos1 + 1);
        int pos3 = line.find('|', pos2 + 1);
        int pos4 = line.find('|', pos3 + 1);
        int pos5 = line.find('|', pos4 + 1);
        int pos6 = line.find('|', pos5 + 1);
        
        accNum = stoi(line.substr(0, pos1));
        type = line.substr(pos1 + 1, pos2 - pos1 - 1);
        balance = stod(line.substr(pos2 + 1, pos3 - pos2 - 1));
        custId = stoi(line.substr(pos3 + 1, pos4 - pos3 - 1));
        name = line.substr(pos4 + 1, pos5 - pos4 - 1);
        phone = line.substr(pos5 + 1, pos6 - pos5 - 1);
        email = line.substr(pos6 + 1);
        
        Customer cust(custId, name, phone, email);
        customers.push_back(cust);
        
        Account* newAccount;
        if(type == "Savings") {
            newAccount = new SavingsAccount(accNum, balance);
        } else {
            newAccount = new CurrentAccount(accNum, balance);
        }
        
        accounts.push_back(newAccount);
    }
    
    file.close();
}
