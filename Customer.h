#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>

using namespace std;

class Customer {
private:
    int customerId;
    string name;
    string phone;
    string email;
    
public:
    Customer(int id, string n, string ph, string em);
    
    int getCustomerId();
    string getName();
    string getPhone();
    string getEmail();
    
    void displayInfo();
};

#endif
