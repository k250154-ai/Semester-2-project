#include "Customer.h"
#include <iostream>

using namespace std;

Customer::Customer(int id, string n, string ph, string em)
    : customerId(id), name(n), phone(ph), email(em) {
}

int Customer::getCustomerId() {
    return customerId;
}

string Customer::getName() {
    return name;
}

string Customer::getPhone() {
    return phone;
}

string Customer::getEmail() {
    return email;
}

void Customer::displayInfo() {
    cout << "Customer ID: " << customerId << " | Name: " << name << endl;
    cout << "Phone: " << phone << " | Email: " << email << endl;
}
