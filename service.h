// service.h - Member 4: Normal Queue (FIFO) + Priority Queue
#ifndef SERVICE_H
#define SERVICE_H
#include "common.h"

const int MAX_REQUESTS = 500;                // max requests ever stored (used for duplicate-ID check)

struct Request {
    int    id;
    int    customerId;
    string type;                             // e.g. Account Enquiry
    int    priority;                         // 0 = normal queue, 1 = High, 2 = Medium, 3 = Low
    int    arrivalSeq;                       // global arrival order (tie-breaker)
    string status;                           // PENDING / SERVED
};

bool loadRequests();                         // call at startup
void normalServiceMenu();                    // main menu option 5
void priorityServiceMenu();                  // main menu option 6
void freeRequests();                         // free linked-list memory on exit

// Used by reports
int getPendingNormalCount();
int getPendingPriorityCount();
int getPendingByPriority(int p);             // p = 1, 2 or 3
int getServedCount();

// Provided by Member 1 (customer module)
bool customerExists(int id);
#endif
