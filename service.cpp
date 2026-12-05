// service.cpp - Member 4
// DSA 1: QUEUE (FIFO)        - linked list with front & rear pointers   -> normal service
// DSA 2: PRIORITY QUEUE      - sorted linked list (priority, arrivalSeq) -> priority service
// File : data/requests.txt  RequestID|CustomerID|RequestType|Priority|ArrivalSequence|Status
#include "service.h"
#include <fstream>
#include <sstream>
#include <cstdio>
#include <cstdlib>
using namespace std;

struct Node { Request data; Node* next; };

// ---- Normal queue state ----
static Node* nFront = NULL;
static Node* nRear  = NULL;
static int   nCount = 0;
// ---- Priority queue state ----
static Node* pHead  = NULL;
static int   pCount = 0;
// ---- Common state ----
static int servedCount = 0;
static int nextRequestId = 7001;
static int nextSeq = 1;
static int seenIds[MAX_REQUESTS];            // every ID in file (pending + served) -> duplicate check
static int seenCount = 0;

static const char* TYPES[] = { "Account Enquiry", "Loan Enquiry", "Card Issue", "Passbook Update", "Complaint" };
static const int TYPE_COUNT = 5;

// ================= QUEUE (FIFO) =================
// enqueue: add at REAR - O(1).   dequeue: remove from FRONT - O(1).
static void enqueueNormal(const Request& r) {
    Node* n = new Node; n->data = r; n->next = NULL;
    if (nRear == NULL) nFront = nRear = n;
    else { nRear->next = n; nRear = n; }
    nCount++;
}
static bool dequeueNormal(Request& out) {
    if (nFront == NULL) return false;
    Node* t = nFront; out = t->data;
    nFront = nFront->next;
    if (nFront == NULL) nRear = NULL;
    delete t; nCount--;
    return true;
}

// ================= PRIORITY QUEUE =================
// Kept sorted: lower priority number first; for EQUAL priority, earlier arrival first.
// enqueue: walk to correct place - O(n) (stable: new node goes AFTER equal priorities).
// dequeue: remove head - O(1).
static void enqueuePriority(const Request& r) {
    Node* n = new Node; n->data = r; n->next = NULL;
    if (pHead == NULL || r.priority < pHead->data.priority) {   // goes before head
        n->next = pHead; pHead = n;
    } else {
        Node* cur = pHead;
        while (cur->next != NULL && cur->next->data.priority <= r.priority) cur = cur->next;
        n->next = cur->next; cur->next = n;
    }
    pCount++;
}
static bool dequeuePriority(Request& out) {
    if (pHead == NULL) return false;
    Node* t = pHead; out = t->data;
    pHead = pHead->next;
    delete t; pCount--;
    return true;
}

void freeRequests() {
    Request tmp;
    while (dequeueNormal(tmp)) {}
    while (dequeuePriority(tmp)) {}
}

int getPendingNormalCount()   { return nCount; }
int getPendingPriorityCount() { return pCount; }
int getServedCount()          { return servedCount; }
int getPendingByPriority(int p) {
    int c = 0;
    for (Node* cur = pHead; cur != NULL; cur = cur->next) if (cur->data.priority == p) c++;
    return c;
}

// ================= HELPERS =================
static bool allDigits(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) if (s[i] < '0' || s[i] > '9') return false;
    return true;
}
static bool isDuplicateId(int id) {
    for (int i = 0; i < seenCount; i++) if (seenIds[i] == id) return true;
    return false;
}
static string priorityName(int p) {
    if (p == 1) return "1 (High / Urgent)";
    if (p == 2) return "2 (Medium)";
    if (p == 3) return "3 (Low)";
    return "Normal (FIFO)";
}
static void writeRequest(ostream& out, const Request& r) {
    out << r.id << DELIM << r.customerId << DELIM << r.type << DELIM
        << r.priority << DELIM << r.arrivalSeq << DELIM << r.status << "\n";
}
static bool parseRequest(const string& line, Request& r) {
    stringstream ss(line);
    string f[6];
    for (int i = 0; i < 6; i++) if (!getline(ss, f[i], DELIM)) return false;
    string extra;
    if (getline(ss, extra, DELIM)) return false;                  // too many fields
    if (!allDigits(f[0]) || !allDigits(f[1]) || f[2].empty() || !allDigits(f[3]) || !allDigits(f[4])) return false;
    int pr = atoi(f[3].c_str());
    if (pr < 0 || pr > 3) return false;
    if (f[5] != "PENDING" && f[5] != "SERVED") return false;
    r.id = atoi(f[0].c_str()); r.customerId = atoi(f[1].c_str()); r.type = f[2];
    r.priority = pr; r.arrivalSeq = atoi(f[4].c_str()); r.status = f[5];
    return true;
}

// ================= FILE HANDLING =================
// Load at startup: read file -> rebuild queues. Bad rows are reported, never silently ignored.
bool loadRequests() {
    nFront = nRear = pHead = NULL; nCount = pCount = servedCount = seenCount = 0;
    int maxId = 7000, maxSeq = 0;
    ifstream in(REQUEST_FILE.c_str());
    if (!in) { cout << "[Info] requests.txt not found. Starting with no requests.\n"; return true; }
    string line; int lineNo = 0, bad = 0;
    while (getline(in, line)) {
        lineNo++;
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;
        Request r;
        if (!parseRequest(line, r)) { cout << "[Warning] Malformed request at line " << lineNo << " skipped.\n"; bad++; continue; }
        if (isDuplicateId(r.id))    { cout << "[Warning] Duplicate request ID " << r.id << " at line " << lineNo << " skipped.\n"; bad++; continue; }
        if (seenCount >= MAX_REQUESTS) { cout << "[Warning] Request capacity reached; rest not loaded.\n"; break; }
        seenIds[seenCount++] = r.id;
        if (r.id > maxId) maxId = r.id;
        if (r.arrivalSeq > maxSeq) maxSeq = r.arrivalSeq;
        if (r.status == "SERVED") servedCount++;
        else if (r.priority == 0) enqueueNormal(r);
        else enqueuePriority(r);       // sorted insert keeps (priority, arrival) order; file is in arrival order
    }
    nextRequestId = maxId + 1; nextSeq = maxSeq + 1;
    cout << "[Info] Requests loaded: " << nCount << " normal pending, " << pCount << " priority pending, " << servedCount << " served.\n";
    if (bad) cout << "[Warning] " << bad << " bad row(s) skipped; they will be dropped if the file is rewritten.\n";
    return true;
}

static bool appendRequest(const Request& r) {                      // ofstream + ios::app
    ofstream out(REQUEST_FILE.c_str(), ios::app);
    if (!out) { cout << "ERROR: Cannot open requests.txt for writing!\n"; return false; }
    writeRequest(out, r);
    out.flush();
    return !out.fail();
}

// Status update: copy every row to a temp file (changing only this request's status), verify, replace.
static bool markServedInFile(int id) {
    ifstream in(REQUEST_FILE.c_str());
    if (!in) { cout << "ERROR: Cannot open requests.txt.\n"; return false; }
    string tmpName = REQUEST_FILE + ".tmp";
    ofstream out(tmpName.c_str());
    if (!out) { cout << "ERROR: Cannot create temp file.\n"; return false; }
    string line; bool found = false;
    while (getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty()) continue;
        Request r;
        if (parseRequest(line, r) && r.id == id) { r.status = "SERVED"; writeRequest(out, r); found = true; }
        else out << line << "\n";                                  // unrelated rows copied unchanged
    }
    in.close(); out.close();
    if (out.fail() || !found) { remove(tmpName.c_str()); cout << "ERROR: Could not update request file. Original kept.\n"; return false; }
    remove(REQUEST_FILE.c_str());
    if (rename(tmpName.c_str(), REQUEST_FILE.c_str()) != 0) { cout << "ERROR: Could not replace original file!\n"; return false; }
    return true;
}

// ================= OPERATIONS =================
static string chooseType() {
    cout << "Request type:\n";
    for (int i = 0; i < TYPE_COUNT; i++) cout << "  " << (i + 1) << ". " << TYPES[i] << "\n";
    while (true) {
        int ch = readInt("Choose (1-5): ");
        if (ch >= 1 && ch <= TYPE_COUNT) return TYPES[ch - 1];
        cout << "Invalid choice.\n";
    }
}
static int choosePriority() {
    cout << "Priority: 1 = High/Urgent (e.g. senior citizen), 2 = Medium, 3 = Low\n";
    while (true) {
        int p = readInt("Priority (1-3): ");
        if (p >= 1 && p <= 3) return p;
        cout << "Priority must be 1, 2 or 3.\n";
    }
}

static void addRequest(bool priorityMode) {
    cout << "\n===== ADD " << (priorityMode ? "PRIORITY" : "NORMAL") << " REQUEST =====\n";
    if (seenCount >= MAX_REQUESTS) { cout << "ERROR: Request storage is full.\n"; return; }
    int cid = readInt("Customer ID: ");
    if (!customerExists(cid)) { cout << "ERROR: Customer " << cid << " not found. Register the customer first.\n"; return; }
    Request r;
    r.id = nextRequestId; r.customerId = cid; r.type = chooseType();
    r.priority = priorityMode ? choosePriority() : 0;
    r.arrivalSeq = nextSeq; r.status = "PENDING";
    if (!appendRequest(r)) return;                                 // only queue it if it was saved
    nextRequestId++; nextSeq++;
    seenIds[seenCount++] = r.id;
    if (priorityMode) enqueuePriority(r); else enqueueNormal(r);
    cout << "Request added successfully! Request ID: " << r.id << ", Arrival #" << r.arrivalSeq
         << ", Priority: " << priorityName(r.priority) << "\n";
}

static void printRequest(const Request& r) {
    cout << "Request " << r.id << " | Customer " << r.customerId << " | " << r.type
         << " | Priority " << priorityName(r.priority) << " | Arrival #" << r.arrivalSeq << "\n";
}

static void showPendingList(Node* head, const char* title) {
    cout << "\n===== " << title << " =====\n";
    if (head == NULL) { cout << "No pending requests.\n"; return; }
    int pos = 1;
    for (Node* cur = head; cur != NULL; cur = cur->next) { cout << pos++ << ". "; printRequest(cur->data); }
}

static void serveFront(bool priorityMode) {
    Node* head = priorityMode ? pHead : nFront;
    if (head == NULL) { cout << "No pending requests to serve.\n"; return; }
    Request r = head->data;
    if (!markServedInFile(r.id)) { cout << "Request NOT served (file error); it stays in the queue.\n"; return; }
    Request out;
    if (priorityMode) dequeuePriority(out); else dequeueNormal(out);
    servedCount++;
    cout << "Now serving: "; printRequest(out);
    cout << "Request marked SERVED and saved.\n";
}

void normalServiceMenu() {
    int ch;
    do {
        cout << "\n===== NORMAL SERVICE QUEUE (FIFO) =====\n1. Add request\n2. Show pending requests\n3. Serve next (oldest first)\n0. Back\n";
        ch = readInt("Enter choice: ");
        switch (ch) {
            case 1: addRequest(false); break;
            case 2: showPendingList(nFront, "PENDING NORMAL REQUESTS (front = next)"); break;
            case 3: serveFront(false); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}

void priorityServiceMenu() {
    int ch;
    do {
        cout << "\n===== PRIORITY SERVICE =====\n1. Add priority request\n2. Show pending (in serving order)\n3. Serve next (highest priority)\n0. Back\n";
        ch = readInt("Enter choice: ");
        switch (ch) {
            case 1: addRequest(true); break;
            case 2: showPendingList(pHead, "PENDING PRIORITY REQUESTS (top = next)"); break;
            case 3: serveFront(true); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}
