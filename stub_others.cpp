// TEMPORARY STUBS so Member 4 can test alone. DELETE this file at integration time.
#include "service.h"
#include "reports.h"
bool   customerExists(int id)  { return id >= 1001 && id <= 1005; }
int    getCustomerCount()      { return 5; }
int    getAccountCount()       { return 5; }
double getTotalDeposits()      { return 5000; }
double getTotalWithdrawals()   { return 2000; }
