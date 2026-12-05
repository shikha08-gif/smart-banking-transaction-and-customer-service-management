// account.h - Member 2: Account Management
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "customer.h"
#include <vector>

struct Account {
    int accountNumber;
    int customerId;
    string accountType;
    double balance;
};

bool loadAccounts();
void adminAccountMenu();
void customerAccountDetails(int customerId);
bool customerHasActiveAccount(int customerId);

#endif
