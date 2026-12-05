// account.cpp - Member 2: Account Management (file handling + account operations)
#include "account.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <cstdio>
#include <limits>
#include <cmath>

using namespace std;

static vector<Account> accounts;

static int findAccountIndex(int number) {
    for (int i = 0; i < static_cast<int>(accounts.size()); ++i)
        if (accounts[i].accountNumber == number) return i;
    return -1;
}

static bool saveAccounts() {
    ofstream out(ACCOUNT_FILE.c_str());
    if (!out) {
        cout << "ERROR: Cannot save account records to " << ACCOUNT_FILE << "\n";
        return false;
    }
    out << fixed << setprecision(2);
    for (const Account& a : accounts)
        out << a.accountNumber << DELIM << a.customerId << DELIM
            << a.accountType << DELIM << a.balance << '\n';
    out.close();
    return static_cast<bool>(out);
}

bool loadAccounts() {
    accounts.clear();
    ifstream in(ACCOUNT_FILE.c_str());
    if (!in) {
        // No account file yet is a normal first-run condition.
        ofstream createFile(ACCOUNT_FILE.c_str());
        if (!createFile) {
            cout << "ERROR: Cannot create " << ACCOUNT_FILE << ". Check the data folder.\n";
            return false;
        }
        cout << "[Info] No existing account records. Starting with an empty list.\n";
        return true;
    }

    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        ++lineNo;
        if (line.empty()) continue;
        stringstream ss(line);
        string numberText, customerText, type, balanceText, extra;
        if (!getline(ss, numberText, DELIM) || !getline(ss, customerText, DELIM) ||
            !getline(ss, type, DELIM) || !getline(ss, balanceText, DELIM) ||
            getline(ss, extra, DELIM)) {
            cout << "[Warning] Invalid account row " << lineNo << " skipped.\n";
            continue;
        }
        try {
            size_t p1 = 0, p2 = 0, p3 = 0;
            Account a;
            a.accountNumber = stoi(numberText, &p1);
            a.customerId = stoi(customerText, &p2);
            a.balance = stod(balanceText, &p3);
            a.accountType = type;
            if (p1 != numberText.size() || p2 != customerText.size() ||
                p3 != balanceText.size() || a.accountNumber <= 0 ||
                a.customerId <= 0 || !isfinite(a.balance) || a.balance < 0 ||
                (type != "Savings" && type != "Current") ||
                findAccountIndex(a.accountNumber) != -1) {
                cout << "[Warning] Invalid or duplicate account row " << lineNo << " skipped.\n";
                continue;
            }
            accounts.push_back(a);
        } catch (...) {
            cout << "[Warning] Invalid account row " << lineNo << " skipped.\n";
        }
    }
    cout << "[Info] Loaded " << accounts.size() << " account(s).\n";
    return true;
}

bool customerHasActiveAccount(int customerId) {
    for (const Account& a : accounts)
        if (a.customerId == customerId) return true;
    return false;
}

static string chooseAccountType() {
    while (true) {
        cout << "Account Type:\n1. Savings\n2. Current\n";
        int choice = readInt("Enter choice: ");
        if (choice == 1) return "Savings";
        if (choice == 2) return "Current";
        cout << "Invalid choice. Select 1 or 2.\n";
    }
}

static void createAccount() {
    cout << "\n--------------- CREATE ACCOUNT ---------------\n";
    int customerId = readInt("Enter Customer ID: ");
    if (!customerExists(customerId)) {
        cout << "Customer not found. Register the customer first.\n";
        return;
    }
    cout << "Customer verified: " << getCustomerName(customerId) << "\n";

    int number = readInt("Enter new Account Number: ");
    if (number <= 0 || findAccountIndex(number) != -1) {
        cout << "Invalid or already-used account number.\n";
        return;
    }

    string type = chooseAccountType();
    double openingBalance;
    while (true) {
        cout << "Enter opening balance: Rs. ";
        if (cin >> openingBalance && isfinite(openingBalance) && openingBalance >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter a valid non-negative amount.\n";
    }

    Account a{number, customerId, type, openingBalance};
    accounts.push_back(a);
    if (!saveAccounts()) {
        accounts.pop_back();
        cout << "Account creation cancelled because saving failed.\n";
        return;
    }
    cout << fixed << setprecision(2)
         << "\nAccount created successfully!\n"
         << "Account Number : " << a.accountNumber << "\n"
         << "Customer ID    : " << a.customerId << "\n"
         << "Opening Balance: Rs. " << a.balance << "\n";
}

static void displayAllAccounts() {
    cout << "\nACCOUNT RECORDS\n";
    cout << "------------------------------------------------------------\n";
    cout << left << setw(17) << "Account No." << setw(15) << "Customer ID"
         << setw(13) << "Type" << "Balance\n";
    cout << "------------------------------------------------------------\n";
    if (accounts.empty()) cout << "No accounts available.\n";
    for (const Account& a : accounts) {
        cout << left << setw(17) << a.accountNumber << setw(15) << a.customerId
             << setw(13) << a.accountType << "Rs. " << fixed << setprecision(2)
             << a.balance << '\n';
    }
    cout << "------------------------------------------------------------\n";
    cout << "Total accounts: " << accounts.size() << '\n';
}

static void searchAccount() {
    int number = readInt("Enter Account Number to search: ");
    int i = findAccountIndex(number);
    if (i == -1) { cout << "Account not found.\n"; return; }
    const Account& a = accounts[i];
    cout << fixed << setprecision(2)
         << "\nAccount found!\nAccount Number : " << a.accountNumber
         << "\nCustomer ID    : " << a.customerId
         << "\nCustomer Name  : " << getCustomerName(a.customerId)
         << "\nAccount Type   : " << a.accountType
         << "\nBalance        : Rs. " << a.balance << '\n';
}

static void updateAccount() {
    int number = readInt("Enter Account Number to update: ");
    int i = findAccountIndex(number);
    if (i == -1) { cout << "Account not found.\n"; return; }
    cout << "Current account type: " << accounts[i].accountType << '\n';
    string oldType = accounts[i].accountType;
    accounts[i].accountType = chooseAccountType();
    if (saveAccounts()) cout << "Account updated successfully.\n";
    else { accounts[i].accountType = oldType; cout << "Update failed; previous details restored.\n"; }
}

static void closeAccount() {
    int number = readInt("Enter Account Number to close: ");
    int i = findAccountIndex(number);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (accounts[i].balance != 0.0) {
        cout << fixed << setprecision(2)
             << "Account cannot be closed. Remaining balance: Rs. "
             << accounts[i].balance << '\n';
        return;
    }
    cout << "Close account " << number << "? (Y/N): ";
    char confirm;
    cin >> confirm;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (confirm != 'Y' && confirm != 'y') { cout << "Closure cancelled.\n"; return; }
    Account removed = accounts[i];
    accounts.erase(accounts.begin() + i);
    if (saveAccounts()) cout << "Account closed successfully.\n";
    else { accounts.insert(accounts.begin() + i, removed); cout << "Closing failed; account restored.\n"; }
}

void adminAccountMenu() {
    int choice;
    do {
        cout << "\n--------------- ACCOUNT MANAGEMENT ---------------\n"
             << "1. Create Account\n2. Display All Accounts\n3. Search Account\n"
             << "4. Update Account\n5. Close Account\n6. Back to Admin Dashboard\n";
        choice = readInt("Enter choice: ");
        switch (choice) {
            case 1: createAccount(); break;
            case 2: displayAllAccounts(); break;
            case 3: searchAccount(); break;
            case 4: updateAccount(); break;
            case 5: closeAccount(); break;
            case 6: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);
}

void customerAccountDetails(int customerId) {
    cout << "\nMY ACCOUNT DETAILS\n";
    bool found = false;
    for (const Account& a : accounts) {
        if (a.customerId == customerId) {
            found = true;
            cout << "Account Number   : " << a.accountNumber << '\n'
                 << "Account Type     : " << a.accountType << '\n'
                 << "Available Balance: Rs. " << fixed << setprecision(2)
                 << a.balance << '\n';
        }
    }
    if (!found) cout << "No account has been created for you yet.\n";
}
