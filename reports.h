// reports.h - Member 4: Banking Reports
#ifndef REPORTS_H
#define REPORTS_H
#include "common.h"
void showReports();                          // main menu option 8

// ---- Functions OTHER members must provide (agree names in the team meeting) ----
int    getCustomerCount();                   // Member 1 (already in customer.h)
int    getAccountCount();                    // Member 2
double getTotalDeposits();                   // Member 2 or 3: sum of SUCCESSFUL deposits
double getTotalWithdrawals();                // Member 2 or 3: sum of SUCCESSFUL withdrawals
#endif
