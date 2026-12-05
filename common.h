// common.h - SHARED by all 4 members. Agree on this BEFORE coding.
#ifndef COMMON_H
#define COMMON_H
#include <iostream>
#include <string>
#include <cctype>
#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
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

// Password input: each typed character is shown as '*'. Backspace works.
// Windows uses conio; Linux/macOS uses termios. Piped input stays visible.
inline string readPassword(const string& prompt) {
#ifdef _WIN32
    while (true) {
        cout << prompt << flush;
        string s;
        int c;
        while ((c = _getch()) != '\r' && c != '\n') {
            if (c == '\b' || c == 127) {
                if (!s.empty()) {
                    s.pop_back();
                    cout << "\b \b" << flush;
                }
            } else if (c == 0 || c == 224) {
                _getch();                         // swallow arrow / function key
            } else if (isprint(static_cast<unsigned char>(c)) && c != DELIM) {
                s.push_back(static_cast<char>(c));
                cout << '*' << flush;
            }
        }
        cout << '\n';
        if (!s.empty()) return s;
        cout << "Input cannot be empty. Try again.\n";
    }
#else
    if (!isatty(STDIN_FILENO)) return readLine(prompt);

    while (true) {
        cout << prompt << flush;
        termios oldt;
        if (tcgetattr(STDIN_FILENO, &oldt) != 0) return readLine(prompt);
        termios newt = oldt;
        newt.c_lflag &= ~(ECHO | ICANON);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);

        string s;
        char c;
        while (read(STDIN_FILENO, &c, 1) == 1 && c != '\n' && c != '\r') {
            if (c == 127 || c == '\b') {
                if (!s.empty()) {
                    s.pop_back();
                    cout << "\b \b" << flush;
                }
            } else if (isprint(static_cast<unsigned char>(c)) && c != DELIM) {
                s.push_back(c);
                cout << '*' << flush;
            }
        }
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        cout << '\n';
        if (!s.empty()) return s;
        cout << "Input cannot be empty. Try again.\n";
    }
#endif
}
#endif
