// common.h - SHARED by all 4 members. Agree on this BEFORE coding.
#ifndef COMMON_H
#define COMMON_H
#include <iostream>
#include <string>
using namespace std;

const char DELIM = '|';                       // field separator in every file
const string CUSTOMER_FILE    = "data/customers.txt";
const string ACCOUNT_FILE     = "data/accounts.txt";
const string TRANSACTION_FILE = "data/transactions.txt";
const string REQUEST_FILE     = "data/requests.txt";

// Safe integer input: keeps asking until a valid number is typed.
inline int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) { cin.ignore(10000, '\n'); return v; }
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Invalid number. Try again.\n";
    }
}

// Safe text input: not empty, must not contain the '|' delimiter.
inline string readLine(const string& prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty() && s.find(DELIM) == string::npos) return s;
        cout << "Input cannot be empty or contain '|'. Try again.\n";
    }
}
#endif
