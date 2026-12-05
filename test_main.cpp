// test_main.cpp - Member 4's standalone test driver (NOT part of the final build)
#include "service.h"
#include "reports.h"
int main() {
    loadRequests();
    int ch;
    do {
        cout << "\n--- MODULE 4 TEST MENU ---\n5. Normal Service Queue\n6. Priority Service\n8. Banking Reports\n9. Save and Exit\n";
        ch = readInt("Enter choice: ");
        if (ch == 5) normalServiceMenu();
        else if (ch == 6) priorityServiceMenu();
        else if (ch == 8) showReports();
        else if (ch != 9) cout << "Invalid choice.\n";
    } while (ch != 9);
    freeRequests();
    return 0;
}
