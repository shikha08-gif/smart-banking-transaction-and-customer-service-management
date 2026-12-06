Module 4 (Member 4): Normal Queue, Priority Queue, Reports
Build test: g++ test_main.cpp service.cpp reports.cpp stub_others.cpp -o m4test
At integration: delete stub_others.cpp and test_main.cpp; call loadRequests(), normalServiceMenu(), priorityServiceMenu(), showReports(), freeRequests() from main.cpp.
requests.txt: RequestID|CustomerID|RequestType|Priority|ArrivalSequence|Status  (Priority 0 = normal FIFO queue, 1-3 = priority queue)
