Smart Banking System - Member 1 + integrated Member 2 Account Management

Build from the M1 folder:
  g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp customer.cpp account.cpp -o bank

Run from this folder so the relative data/ paths work:
  .\bank.exe       (Windows)
  ./bank           (Linux/macOS)

Admin credentials:
  Admin ID : admin
  Password : admin123

Customer login uses Customer ID + 10-digit contact as the password.

Data files (fields separated by |):
  data/customers.txt: CustomerID|Name|AccountType|Contact
  data/accounts.txt: AccountNumber|CustomerID|AccountType|Balance

Account Management is integrated into Admin Dashboard option 2. Account numbers
are entered by the admin; they must be unique. Accounts with a non-zero balance
cannot be closed. The customer deletion rule checks the account list.
