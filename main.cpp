#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include "Bank.h"

using namespace std;

void clearScreen() {
    system("cls");
}

void pauseScreen() {
    cout << "\nPress Enter to continue..." << endl;
    cin.ignore();
    cin.get();
}

void displayWelcome() {
    clearScreen();
    cout << "\n\n";
    cout << "     =====================================================" << endl;
    cout << "     |                                                   |" << endl;
    cout << "     |        WELCOME TO BANKING SYSTEM                  |" << endl;
    cout << "     |                                                   |" << endl;
    cout << "     |    Manage your accounts with ease                 |" << endl;
    cout << "     |                                                   |" << endl;
    cout << "     =====================================================" << endl;
    cout << "\n" << endl;
    pauseScreen();
}

void displayMenu() {
    clearScreen();
    cout << "\n";
    cout << "     =====================================================" << endl;
    cout << "     |          MAIN MENU                               |" << endl;
    cout << "     =====================================================" << endl;
    cout << "     |  1. Create Account                               |" << endl;
    cout << "     |  2. Deposit Money                                |" << endl;
    cout << "     |  3. Withdraw Money                               |" << endl;
    cout << "     |  4. Transfer Money                               |" << endl;
    cout << "     |  5. View Account Details                         |" << endl;
    cout << "     |  6. View Transaction History                     |" << endl;
    cout << "     |  7. Display All Accounts                         |" << endl;
    cout << "     |  8. Exit                                         |" << endl;
    cout << "     =====================================================" << endl;
    cout << "\n     Enter choice: ";
}

void handleCreateAccount(Bank& bank) {
    clearScreen();
    cout << "\n     CREATE NEW ACCOUNT\n" << endl;
    
    string name, phone, email, type;
    double balance;
    
    cout << "  Enter customer name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "  Enter phone number: ";
    getline(cin, phone);
    
    cout << "  Enter email: ";
    getline(cin, email);
    
    cout << "  Account type (Savings/Current): ";
    getline(cin, type);
    
    cout << "  Initial balance: ";
    cin >> balance;
    
    int accNum = bank.createAccount(name, phone, email, type, balance);
    
    if(accNum != -1) {
        cout << "\n  Account created successfully!" << endl;
        cout << "  Account Number: " << accNum << endl;
    } else {
        cout << "\n  Failed to create account!" << endl;
    }
    
    pauseScreen();
}

void handleDeposit(Bank& bank) {
    clearScreen();
    cout << "\n     DEPOSIT MONEY\n" << endl;
    
    int accNum;
    double amount;
    
    cout << "  Enter account number: ";
    cin >> accNum;
    
    cout << "  Enter amount: ";
    cin >> amount;
    
    if(bank.depositMoney(accNum, amount)) {
        cout << "\n  Deposit successful!" << endl;
        cout << "  Amount deposited: Rs. " << fixed << setprecision(2) << amount << endl;
    } else {
        cout << "\n  Deposit failed!" << endl;
    }
    
    pauseScreen();
}

void handleWithdraw(Bank& bank) {
    clearScreen();
    cout << "\n     WITHDRAW MONEY\n" << endl;
    
    int accNum;
    double amount;
    
    cout << "  Enter account number: ";
    cin >> accNum;
    
    cout << "  Enter amount: ";
    cin >> amount;
    
    if(bank.withdrawMoney(accNum, amount)) {
        cout << "\n  Withdrawal successful!" << endl;
        cout << "  Amount withdrawn: Rs. " << fixed << setprecision(2) << amount << endl;
    } else {
        cout << "\n  Withdrawal failed!" << endl;
    }
    
    pauseScreen();
}

void handleTransfer(Bank& bank) {
    clearScreen();
    cout << "\n     TRANSFER MONEY\n" << endl;
    
    int fromAcc, toAcc;
    double amount;
    
    cout << "  Enter source account number: ";
    cin >> fromAcc;
    
    cout << "  Enter destination account number: ";
    cin >> toAcc;
    
    cout << "  Enter amount to transfer: ";
    cin >> amount;
    
    if(bank.transferMoney(fromAcc, toAcc, amount)) {
        cout << "\n  Transfer successful!" << endl;
        cout << "  Amount transferred: Rs. " << fixed << setprecision(2) << amount << endl;
    } else {
        cout << "\n  Transfer failed!" << endl;
    }
    
    pauseScreen();
}

void handleViewDetails(Bank& bank) {
    clearScreen();
    cout << "\n     VIEW ACCOUNT DETAILS\n" << endl;
    
    int accNum;
    cout << "  Enter account number: ";
    cin >> accNum;
    
    bank.showAccountDetails(accNum);
    
    pauseScreen();
}

void handleViewTransactions(Bank& bank) {
    clearScreen();
    cout << "\n";
    
    int accNum;
    cout << "     Enter account number: ";
    cin >> accNum;
    
    bank.showTransactionHistory(accNum);
    
    pauseScreen();
}

void handleDisplayAll(Bank& bank) {
    clearScreen();
    bank.displayAllAccounts();
    
    pauseScreen();
}

int main() {
    Bank bank;
    bank.loadFromFile();
    int choice;
    bool running = true;
    
    displayWelcome();
    
    while(running) {
        displayMenu();
        cin >> choice;
        
        switch(choice) {
            case 1:
                handleCreateAccount(bank);
                break;
            case 2:
                handleDeposit(bank);
                break;
            case 3:
                handleWithdraw(bank);
                break;
            case 4:
                handleTransfer(bank);
                break;
            case 5:
                handleViewDetails(bank);
                break;
            case 6:
                handleViewTransactions(bank);
                break;
            case 7:
                handleDisplayAll(bank);
                break;
            case 8:
                cout << "\n     Saving data..." << endl;
                bank.saveToFile();
                cout << "     Thank you for using our banking system!" << endl;
                cout << "     Goodbye!\n" << endl;
                running = false;
                break;
            default:
                cout << "\n     Invalid choice! Please try again." << endl;
                pauseScreen();
        }
    }
    
    return 0;
}
