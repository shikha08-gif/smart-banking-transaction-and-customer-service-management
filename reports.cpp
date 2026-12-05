// reports.cpp - Member 4: read-only summary built from the other modules' data
#include "reports.h"
#include "service.h"
#include <iomanip>
using namespace std;

void showReports() {
    cout << "\n========== BANKING REPORTS ==========\n";
    cout << "Total customers          : " << getCustomerCount() << "\n";
    cout << "Total accounts           : " << getAccountCount() << "\n";
    cout << fixed << setprecision(2);
    cout << "Successful deposits      : Rs. " << getTotalDeposits() << "\n";
    cout << "Successful withdrawals   : Rs. " << getTotalWithdrawals() << "\n";
    cout << "Net inflow               : Rs. " << (getTotalDeposits() - getTotalWithdrawals()) << "\n";
    cout << "\n--- Service requests ---\n";
    cout << "Pending (normal queue)   : " << getPendingNormalCount() << "\n";
    cout << "Pending (priority queue) : " << getPendingPriorityCount() << "\n";
    for (int p = 1; p <= 3; p++)
        cout << "   Priority " << p << "            : " << getPendingByPriority(p) << "\n";
    cout << "Total pending            : " << (getPendingNormalCount() + getPendingPriorityCount()) << "\n";
    cout << "Requests served so far   : " << getServedCount() << "\n";
}
