// customer.cpp - Member 1: Customer Management (Array + Linear Search + Bubble Sort + File Handling)
#include "customer.h"
#include "account.h"
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cctype>
using namespace std;

static Customer customers[MAX_CUSTOMERS];    // DSA: ARRAY (our own, not STL)
static int customerCount = 0;

static string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

static bool allDigits(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

// DSA: LINEAR SEARCH by ID - O(n). Returns index or -1.
static int findIndexById(int id) {
    for (int i = 0; i < customerCount; i++)
        if (customers[i].id == id) return i;
    return -1;
}

// DSA: LINEAR SEARCH by name (case-insensitive, partial match allowed).
static void searchByName(const string& key) {
    string k = toLower(key);
    bool found = false;
    for (int i = 0; i < customerCount; i++) {
        if (toLower(customers[i].name).find(k) != string::npos) {
            cout << customers[i].id << " | " << customers[i].name << " | "
                 << customers[i].accountType << " | " << customers[i].contact << "\n";
            found = true;
        }
    }
    if (!found) cout << "No customer found with that name.\n";
}

int getCustomerCount() { return customerCount; }
bool customerExists(int id) { return findIndexById(id) != -1; }
string getCustomerName(int id) {
    int i = findIndexById(id);
    return i == -1 ? "" : customers[i].name;
}

// ---------- FILE HANDLING ----------
// Format: CustomerID|Name|AccountType|Contact
static bool parseLine(const string& line, Customer& c) {
    stringstream ss(line);
    string f[4];
    for (int i = 0; i < 4; i++) if (!getline(ss, f[i], DELIM)) return false;
    string extra;
    if (getline(ss, extra, DELIM)) return false;          // too many fields
    if (!allDigits(f[0]) || f[1].empty() || f[2].empty() || !allDigits(f[3])) return false;
    c.id = atoi(f[0].c_str()); c.name = f[1]; c.accountType = f[2]; c.contact = f[3];
    return true;
}

bool loadCustomers() {                                    // ifstream: read at startup
    customerCount = 0;
    ifstream in(CUSTOMER_FILE.c_str());
    if (!in) { cout << "[Info] customers.txt not found. Starting with an empty list.\n"; return true; }
    string line; int lineNo = 0, bad = 0;
    while (getline(in, line)) {
        lineNo++;
        if (line.empty()) continue;
        Customer c;
        if (!parseLine(line, c)) { cout << "[Warning] Malformed row at line " << lineNo << " skipped.\n"; bad++; continue; }
        if (findIndexById(c.id) != -1) { cout << "[Warning] Duplicate ID " << c.id << " at line " << lineNo << " skipped.\n"; bad++; continue; }
        if (customerCount >= MAX_CUSTOMERS) { cout << "[Warning] Capacity reached; remaining rows not loaded.\n"; break; }
        customers[customerCount++] = c;
    }
    cout << "[Info] Loaded " << customerCount << " customer(s).\n";
    if (bad) cout << "[Warning] " << bad << " bad row(s) were skipped. Fix them in the file before update/delete, or they will be dropped on rewrite.\n";
    return true;
}

static bool appendToFile(const Customer& c) {              // ofstream + ios::app: add without erasing
    ofstream out(CUSTOMER_FILE.c_str(), ios::app);
    if (!out) {
        cout << "ERROR: Cannot open " << CUSTOMER_FILE << " for writing!\n";
        return false;
    }
    out << c.id << DELIM << c.name << DELIM << c.accountType << DELIM << c.contact << "\n";
    out.close();
    if (!out) {
        cout << "ERROR: Could not write customer record to " << CUSTOMER_FILE << ".\n";
        return false;
    }
    return true;
}

// Update/Delete: write everything to a temp file, check success, then replace original.
static bool rewriteFile() {
    string tmp = CUSTOMER_FILE + ".tmp";
    ofstream out(tmp.c_str());
    if (!out) { cout << "ERROR: Cannot create temp file.\n"; return false; }
    for (int i = 0; i < customerCount; i++)
        out << customers[i].id << DELIM << customers[i].name << DELIM
            << customers[i].accountType << DELIM << customers[i].contact << "\n";
    out.close();
    if (out.fail()) { remove(tmp.c_str()); cout << "ERROR: Write failed. Original file kept.\n"; return false; }
    remove(CUSTOMER_FILE.c_str());
    if (rename(tmp.c_str(), CUSTOMER_FILE.c_str()) != 0) { cout << "ERROR: Could not replace original file!\n"; return false; }
    return true;
}

// ---------- OPERATIONS ----------
static void printHeader() { cout << "ID   | Name | Type | Contact\n------------------------------\n"; }
static void printOne(const Customer& c) {
    cout << c.id << " | " << c.name << " | " << c.accountType << " | " << c.contact << "\n";
}

static string readAccountType() {
    while (true) {
        cout << "\nSelect account type:\n"
             << "  1. Savings Account\n"
             << "  2. Current Account\n";
        int ch = readInt("Enter option (1 or 2): ");
        if (ch == 1) return "Savings";
        if (ch == 2) return "Current";
        cout << "Invalid option. Please enter 1 for Savings or 2 for Current.\n";
    }
}
static string readContact() {
    while (true) {
        string s = readLine("Contact (10 digits): ");
        if (s.size() == 10 && allDigits(s)) return s;
        cout << "Contact must be exactly 10 digits.\n";
    }
}

static void addCustomer(bool isRegistration = false) {
    cout << "\n===== ADD CUSTOMER =====\n";
    if (customerCount >= MAX_CUSTOMERS) { cout << "ERROR: Array is full (" << MAX_CUSTOMERS << ").\n"; return; }
    int id = readInt("Customer ID: ");
    if (id <= 0) { cout << "ERROR: ID must be positive.\n"; return; }
    if (findIndexById(id) != -1) { cout << "ERROR: Customer ID " << id << " already exists. Duplicate rejected.\n"; return; }
    Customer c; c.id = id;
    c.name = readLine("Name: ");
    c.accountType = readAccountType();
    c.contact = readContact();
    customers[customerCount++] = c;
    if (!appendToFile(c)) {
        customerCount--;
        cout << "Customer was not saved; check the data folder and run location.\n";
        return;
    }
    if (isRegistration) {
        cout << "Registration successful!\n"
             << "Your customer ID is: " << c.id << "\n"
             << "Please remember your customer ID.\n";
    } else {
        cout << "Customer added and saved to " << CUSTOMER_FILE << " successfully!\n";
    }
}

void registerNewCustomer() { addCustomer(true); }

bool authenticateCustomer(int id, const string& contact) {
    int i = findIndexById(id);
    if (i == -1) return false;
    return customers[i].contact == contact;
}

void customerSelfMenu(int id) {
    int ch;
    do {
        cout << "\n===== CUSTOMER PORTAL (" << getCustomerName(id) << ") =====\n"
             << "1. View my details\n2. View my account details\n0. Logout\n";
        ch = readInt("Enter choice: ");
        if (ch == 1) {
            int i = findIndexById(id);
            if (i == -1) { cout << "Customer record missing.\n"; return; }
            printHeader();
            printOne(customers[i]);
        } else if (ch == 2) {
            customerAccountDetails(id);
        } else if (ch != 0) cout << "Invalid choice.\n";
    } while (ch != 0);
    cout << "Logged out.\n";
}

static void displayCustomers() {
    cout << "\n===== ALL CUSTOMERS (" << customerCount << ") =====\n";
    if (customerCount == 0) { cout << "No customers yet.\n"; return; }
    printHeader();
    for (int i = 0; i < customerCount; i++) printOne(customers[i]);
}

static void searchCustomer() {
    cout << "\n===== SEARCH =====\n1. By ID\n2. By Name\n";
    int ch = readInt("Choice: ");
    if (ch == 1) {
        int i = findIndexById(readInt("Enter ID: "));
        if (i == -1) cout << "Customer not found.\n"; else { printHeader(); printOne(customers[i]); }
    } else if (ch == 2) {
        searchByName(readLine("Enter name (or part of it): "));
    } else cout << "Invalid choice.\n";
}

static void updateCustomer() {
    cout << "\n===== UPDATE CUSTOMER =====\n";
    int i = findIndexById(readInt("Enter ID to update: "));
    if (i == -1) { cout << "Customer not found.\n"; return; }
    Customer old = customers[i];
    printHeader(); printOne(old);
    customers[i].name = readLine("New name: ");
    customers[i].accountType = readAccountType();
    customers[i].contact = readContact();
    if (rewriteFile()) cout << "Customer updated successfully!\n";
    else customers[i] = old;                               // undo in memory if file failed
}

static void deleteCustomer() {
    cout << "\n===== DELETE CUSTOMER =====\n";
    int id = readInt("Enter ID to delete: ");
    int i = findIndexById(id);
    if (i == -1) { cout << "Customer not found.\n"; return; }
    if (customerHasActiveAccount(id)) { cout << "ERROR: Customer has an active account and cannot be deleted.\n"; return; }
    Customer removed = customers[i];
    for (int j = i; j < customerCount - 1; j++) customers[j] = customers[j + 1];   // shift left
    customerCount--;
    if (rewriteFile()) cout << "Customer deleted successfully!\n";
    else {                                                 // restore if file failed
        for (int j = customerCount; j > i; j--) customers[j] = customers[j - 1];
        customers[i] = removed; customerCount++;
    }
}

// DSA: BUBBLE SORT - O(n^2) worst, O(n) best (swapped flag). Sorts memory only, not the file.
static void bubbleSort(bool byName) {
    for (int pass = 0; pass < customerCount - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < customerCount - 1 - pass; j++) {
            bool outOfOrder = byName ? (toLower(customers[j].name) > toLower(customers[j + 1].name))
                                     : (customers[j].id > customers[j + 1].id);
            if (outOfOrder) { Customer t = customers[j]; customers[j] = customers[j + 1]; customers[j + 1] = t; swapped = true; }
        }
        if (!swapped) break;
    }
}

static void sortCustomers() {
    cout << "\n===== SORT =====\n1. By ID\n2. By Name\n";
    int ch = readInt("Choice: ");
    if (ch != 1 && ch != 2) { cout << "Invalid choice.\n"; return; }
    bubbleSort(ch == 2);
    cout << "Sorted successfully.\n";
    displayCustomers();
}

void customerMenu() {
    int ch;
    do {
        cout << "\n===== CUSTOMER MANAGEMENT =====\n1. Add\n2. Display all\n3. Search\n4. Update\n5. Delete\n6. Sort\n0. Back\n";
        ch = readInt("Enter choice: ");
        switch (ch) {
            case 1: addCustomer(); break;
            case 2: displayCustomers(); break;
            case 3: searchCustomer(); break;
            case 4: updateCustomer(); break;
            case 5: deleteCustomer(); break;
            case 6: sortCustomers(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}

void searchAndSortMenu() {
    int ch;
    do {
        cout << "\n===== SEARCH AND SORT =====\n1. Search customer\n2. Sort customers\n0. Back\n";
        ch = readInt("Enter choice: ");
        if (ch == 1) searchCustomer(); else if (ch == 2) sortCustomers();
        else if (ch != 0) cout << "Invalid choice.\n";
    } while (ch != 0);
}
