#include <iostream>
#include <fstream>
#include <cctype>

namespace doubly_impl {

struct Node { int data; Node* prev; Node* next; Node(int d): data(d), prev(nullptr), next(nullptr) {} };

static int Count(Node* head) {
    int c = 0; for (Node* cur = head; cur; cur = cur->next) ++c; return c;
}

static void Print(Node* head) {
    std::cout << "["; for (Node* cur = head; cur; cur = cur->next) { std::cout << cur->data; if (cur->next) std::cout << ", "; } std::cout << "]\n";
}

static void PrintReverse(Node* head) {
    Node* tail = head; while (tail && tail->next) tail = tail->next;
    std::cout << "["; for (Node* cur = tail; cur; cur = cur->prev) { std::cout << cur->data; if (cur->prev) std::cout << ", "; } std::cout << "]\n";
}

static Node* AddFirst(Node* head, int v) {
    Node* node = new Node(v);
    node->next = head; if (head) head->prev = node; return node;
}

static Node* AddLast(Node* head, int v) {
    Node* node = new Node(v);
    if (!head) return node;
    Node* tail = head; while (tail->next) tail = tail->next;
    tail->next = node; node->prev = tail; return head;
}

static Node* AddMiddle(Node* head, int v) {
    int n = Count(head); int idx = n / 2;
    if (!head || idx <= 0) return AddFirst(head, v);
    Node* cur = head; for (int i = 0; i < idx; ++i) cur = cur->next;
    Node* node = new Node(v);
    node->prev = cur ? cur->prev : nullptr; node->next = cur;
    if (cur) { if (cur->prev) cur->prev->next = node; cur->prev = node; }
    if (node->prev == nullptr) head = node;
    return head;
}

static Node* PopFront(Node* head) {
    if (!head) return nullptr; Node* h = head; head = head->next; if (head) head->prev = nullptr; delete h; return head;
}

static Node* PopBack(Node* head) {
    if (!head) return nullptr; Node* tail = head; while (tail->next) tail = tail->next; Node* newTail = tail->prev; if (newTail) newTail->next = nullptr; else head = nullptr; delete tail; return head;
}

static Node* RemoveMiddle(Node* head) {
    int n = Count(head); if (n == 0) return head; if (n <= 2) return PopFront(head);
    int idx = n / 2; Node* cur = head; for (int i = 0; i < idx; ++i) cur = cur->next;
    if (cur->prev) cur->prev->next = cur->next; else head = cur->next;
    if (cur->next) cur->next->prev = cur->prev; delete cur; return head;
}

static Node* DeleteValue(Node* head, int v) {
    Node* cur = head; while (cur && cur->data != v) cur = cur->next; if (!cur) return head;
    if (cur->prev) cur->prev->next = cur->next; else head = cur->next;
    if (cur->next) cur->next->prev = cur->prev; delete cur; return head;
}

static Node* RemoveIfEven(Node* head) {
    Node* cur = head; while (cur) {
        if (cur->data % 2 == 0) { Node* toDel = cur; cur = cur->next; if (toDel->prev) toDel->prev->next = toDel->next; else head = toDel->next; if (toDel->next) toDel->next->prev = toDel->prev; delete toDel; }
        else cur = cur->next;
    } return head;
}

static Node* ReadFromFile(const char* path) {
    std::ifstream in(path);
    if (!in) { std::cerr << "Cannot open file: " << path << "\n"; return nullptr; }
    Node* head = nullptr;
    bool neg = false; long val = 0; bool inNum = false;
    while (true) {
        int ch = in.get();
        if (ch == EOF) { if (inNum) head = AddLast(head, (int)(neg ? -val : val)); break; }
        if (ch == '-') { if (inNum) { head = AddLast(head, (int)(neg ? -val : val)); inNum = false; val = 0; neg = false; } neg = true; }
        else if (std::isdigit(ch)) { inNum = true; val = val * 10 + (ch - '0'); }
        else { if (inNum) { head = AddLast(head, (int)(neg ? -val : val)); inNum = false; val = 0; neg = false; } }
    }
    return head;
}

} // namespace doubly_impl

void run_doubly(const char* file) {
    using namespace doubly_impl;
    std::cout << "\n=== Двусвязный список ===\n";
    Node* head = ReadFromFile(file);
    std::cout << "Initial forward: "; Print(head);
    std::cout << "Initial backward: "; PrintReverse(head);
    std::cout << "Count: " << Count(head) << "\n";

    head = AddFirst(head, 3); std::cout << "After AddFirst(3): "; Print(head);
    head = AddMiddle(head, 77); std::cout << "After AddMiddle(77): "; Print(head);
    head = AddLast(head, 99); std::cout << "After AddLast(99): "; Print(head);

    head = RemoveIfEven(head); std::cout << "After RemoveIfEven: "; Print(head);

    head = PopFront(head); std::cout << "After PopFront: "; Print(head);
    head = RemoveMiddle(head); std::cout << "After RemoveMiddle: "; Print(head);
    head = PopBack(head); std::cout << "After PopBack: "; Print(head);

    while (head) head = PopFront(head);
}
