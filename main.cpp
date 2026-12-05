// main.cpp - Front door, then the existing admin dashboard after login.
#include "customer.h"
#include "account.h"
// #include "account.h"      // Member 2
// #include "transaction.h"  // Member 3
// #include "service.h"      // Member 4
// #include "reports.h"      // Member 4

const string ADMIN_ID   = "admin";
const string ADMIN_PASS = "admin123";

// Existing ABC BANK menu. Choice 9 logs out and returns to the front screen.
static void adminDashboard() {
    int ch;
    do {
        cout << "\n========== ABC BANK ==========\n"
             << "1. Customer Management\n2. Account Management\n3. Deposit / Withdrawal\n"
             << "4. Transaction History\n5. Normal Service Queue\n6. Priority Service\n"
             << "7. Search and Sort\n8. Banking Reports\n9. Logout\n";
        ch = readInt("Enter choice: ");
        switch (ch) {
            case 1: customerMenu(); break;
            case 2: adminAccountMenu(); break;
            case 3: cout << "[Member 2 module not integrated yet]\n"; break;
            case 4: cout << "[Member 3 module not integrated yet]\n"; break;
            case 5: cout << "[Member 4 module not integrated yet]\n"; break;
            case 6: cout << "[Member 4 module not integrated yet]\n"; break;
            case 7: searchAndSortMenu(); break;
            case 8: cout << "[Member 4 module not integrated yet]\n"; break;
            case 9: cout << "Admin logged out.\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 9);
}

static bool adminLogin() {
    cout << "\n===== ADMIN LOGIN =====\n";
    string id = readLine("Admin ID: ");
    string pass = readPassword("Password: ");
    if (id == ADMIN_ID && pass == ADMIN_PASS) {
        cout << "Login successful. Welcome, Admin.\n";
        return true;
    }
    cout << "Invalid Admin ID or Password.\n";
    return false;
}

static void customerLogin() {
    cout << "\n===== CUSTOMER LOGIN =====\n";
    int id = readInt("Customer ID: ");
    string contact = readPassword("Contact (used as password): ");
    if (!authenticateCustomer(id, contact)) {
        cout << "Invalid Customer ID or Contact.\n";
        return;
    }
    cout << "Login successful. Welcome, " << getCustomerName(id) << ".\n";
    customerSelfMenu(id);
}

static void showFrontMenu() {
    cout << "\n========================================================\n"
         << "       SMART BANKING MANAGEMENT SYSTEM\n"
         << "========================================================\n"
         << "1. Admin Login\n"
         << "2. Customer Login\n"
         << "3. Customer Registration\n"
         << "4. Exit\n";
}

int main() {
    loadCustomers();
    loadAccounts();

    int ch;
    do {
        showFrontMenu();
        ch = readInt("Enter choice: ");
        switch (ch) {
            case 1:
                if (adminLogin()) adminDashboard();
                break;
            case 2:
                customerLogin();
                break;
            case 3:
                registerNewCustomer();
                break;
            case 4:
                cout << "Data saved. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (ch != 4);
    return 0;
}
