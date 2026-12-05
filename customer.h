// customer.h - Member 1
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "common.h"

const int MAX_CUSTOMERS = 100;               // array capacity

struct Customer {
    int    id;
    string name;
    string accountType;                      // Savings / Current
    string contact;                          // 10 digits
};

bool   loadCustomers();                      // call at startup
void   customerMenu();                       // submenu for option 1
void   searchAndSortMenu();                  // option 7 (customer part)
void   registerNewCustomer();                // front-menu registration
bool   authenticateCustomer(int id, const string& contact);
void   customerSelfMenu(int id);             // after customer login

// Functions OTHER members can call:
int    getCustomerCount();
bool   customerExists(int id);
string getCustomerName(int id);              // "" if not found

// Member 2 must provide this (used for the "no delete if active account" rule)
bool   customerHasActiveAccount(int customerId);
#endif
