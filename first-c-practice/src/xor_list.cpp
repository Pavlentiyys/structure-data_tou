#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdint>

namespace xor_impl {

struct Node { int data; Node* xpn; Node(int d): data(d), xpn(nullptr) {} };

static Node* XORp(Node* a, Node* b) { return (Node*)((uintptr_t)(a) ^ (uintptr_t)(b)); }

static int Count(Node* head) {
    int c = 0; Node* prev = nullptr; Node* cur = head; while (cur) { ++c; Node* next = XORp(prev, cur->xpn); prev = cur; cur = next; } return c;
}

static void Print(Node* head) {
    std::cout << "["; Node* prev = nullptr; Node* cur = head; bool first = true; while (cur) { if (!first) std::cout << ", "; first = false; std::cout << cur->data; Node* next = XORp(prev, cur->xpn); prev = cur; cur = next; } std::cout << "]\n";
}

static void PrintReverse(Node* head) {
    // find tail
    Node* prev = nullptr; Node* cur = head; while (cur) { Node* next = XORp(prev, cur->xpn); if (!next) break; prev = cur; cur = next; }
    Node* next = nullptr; // reuse as next pointer from tail backward
    std::cout << "["; bool first = true; while (cur) { if (!first) std::cout << ", "; first = false; std::cout << cur->data; Node* p = XORp(cur->xpn, next); next = cur; cur = p; } std::cout << "]\n";
}

static Node* AddFirst(Node* head, int v) {
    Node* node = new Node(v);
    node->xpn = XORp(nullptr, head);
    if (head) { Node* headNext = XORp(nullptr, head->xpn); head->xpn = XORp(node, headNext); }
    return node;
}

static Node* AddLast(Node* head, int v) {
    Node* node = new Node(v);
    if (!head) { node->xpn = XORp(nullptr, nullptr); return node; }
    Node* prev = nullptr; Node* cur = head; while (true) { Node* next = XORp(prev, cur->xpn); if (!next) break; prev = cur; cur = next; }
    // cur is tail
    node->xpn = XORp(cur, nullptr);
    Node* curPrev = XORp(cur->xpn, nullptr); cur->xpn = XORp(curPrev, node);
    return head;
}

static Node* AddMiddle(Node* head, int v) {
    int n = Count(head); int idx = n / 2;
    if (!head || idx <= 0) return AddFirst(head, v);
    Node* prev = nullptr; Node* cur = head; for (int i = 0; i < idx; ++i) { Node* next = XORp(prev, cur->xpn); prev = cur; cur = next; }
    Node* node = new Node(v);
    node->xpn = XORp(prev, cur);
    // fix prev
    if (prev) { Node* prevPrev = XORp(prev->xpn, cur); prev->xpn = XORp(prevPrev, node); } else head = node;
    // fix cur
    if (cur) { Node* curNext = XORp(prev, cur->xpn); cur->xpn = XORp(node, curNext); }
    return head;
}

static Node* PopFront(Node* head) {
    if (!head) return nullptr; Node* node = head; Node* next = XORp(nullptr, node->xpn); if (next) { Node* nn = XORp(node, next->xpn); next->xpn = XORp(nullptr, nn); } delete node; return (next);
}

static Node* PopBack(Node* head) {
    if (!head) return nullptr; Node* prev = nullptr; Node* cur = head; while (true) { Node* next = XORp(prev, cur->xpn); if (!next) break; prev = cur; cur = next; }
    // cur is tail
    if (!prev) { delete cur; return nullptr; }
    Node* prevPrev = XORp(prev->xpn, cur); prev->xpn = XORp(prevPrev, nullptr); delete cur; return head;
}

static Node* RemoveMiddle(Node* head) {
    int n = Count(head); if (n == 0) return head; if (n <= 2) return PopFront(head);
    int idx = n / 2; Node* prev = nullptr; Node* cur = head; for (int i = 0; i < idx; ++i) { Node* next = XORp(prev, cur->xpn); prev = cur; cur = next; }
    Node* next = XORp(prev, cur->xpn);
    if (prev) { Node* prevPrev = XORp(prev->xpn, cur); prev->xpn = XORp(prevPrev, next); } else head = next;
    if (next) { Node* nextNext = XORp(cur, next->xpn); next->xpn = XORp(prev, nextNext); }
    delete cur; return head;
}

static Node* DeleteValue(Node* head, int v) {
    Node* prev = nullptr; Node* cur = head; while (cur && cur->data != v) { Node* next = XORp(prev, cur->xpn); prev = cur; cur = next; }
    if (!cur) return head;
    Node* next = XORp(prev, cur->xpn);
    if (prev) { Node* prevPrev = XORp(prev->xpn, cur); prev->xpn = XORp(prevPrev, next); } else head = next;
    if (next) { Node* nextNext = XORp(cur, next->xpn); next->xpn = XORp(prev, nextNext); }
    delete cur; return head;
}

static Node* RemoveIfEven(Node* head) {
    Node* prev = nullptr; Node* cur = head; while (cur) { if (cur->data % 2 == 0) { Node* next = XORp(prev, cur->xpn); if (prev) { Node* prevPrev = XORp(prev->xpn, cur); prev->xpn = XORp(prevPrev, next); } else head = next; if (next) { Node* nextNext = XORp(cur, next->xpn); next->xpn = XORp(prev, nextNext); } delete cur; cur = next; } else { Node* next = XORp(prev, cur->xpn); prev = cur; cur = next; } } return head;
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

} // namespace xor_impl

void run_xor(const char* file) {
    using namespace xor_impl;
    std::cout << "\n=== XOR-список ===\n";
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
