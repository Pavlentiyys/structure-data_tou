#include <iostream>
#include <fstream>
#include <cctype>

namespace circular_impl {

struct Node { int data; Node* next; Node(int d): data(d), next(nullptr) {} };

static int Count(Node* head) {
    if (!head) return 0;
    int c = 0; Node* cur = head;
    do { ++c; cur = cur->next; } while (cur && cur != head);
    return c;
}

static void Print(Node* head) {
    std::cout << "[";
    if (head) {
        Node* cur = head; bool first = true;
        do { if (!first) std::cout << ", "; first = false; std::cout << cur->data; cur = cur->next; } while (cur != head);
    }
    std::cout << "]\n";
}

static void PrintReverse(Node* head) {
    int n = Count(head);
    std::cout << "[";
    if (n > 0) {
        int* buf = new int[n];
        Node* cur = head;
        for (int i = 0; i < n; ++i) { buf[i] = cur->data; cur = cur->next; }
        for (int i = n - 1; i >= 0; --i) { std::cout << buf[i]; if (i) std::cout << ", "; }
        delete[] buf;
    }
    std::cout << "]\n";
}

static Node* AddFirst(Node* head, int v) {
    Node* node = new Node(v);
    if (!head) { node->next = node; return node; }
    // find tail
    Node* tail = head; while (tail->next != head) tail = tail->next;
    node->next = head; tail->next = node; return node;
}

static Node* AddLast(Node* head, int v) {
    Node* node = new Node(v);
    if (!head) { node->next = node; return node; }
    Node* tail = head; while (tail->next != head) tail = tail->next;
    tail->next = node; node->next = head; return head;
}

static Node* AddMiddle(Node* head, int v) {
    int n = Count(head); int idx = n / 2;
    if (!head || idx <= 0) return AddFirst(head, v);
    Node* prev = head; for (int i = 1; i < idx; ++i) prev = prev->next;
    Node* node = new Node(v); node->next = prev->next; prev->next = node; return head;
}

static Node* PopFront(Node* head) {
    if (!head) return nullptr;
    if (head->next == head) { delete head; return nullptr; }
    Node* tail = head; while (tail->next != head) tail = tail->next;
    Node* newHead = head->next; tail->next = newHead; delete head; return newHead;
}

static Node* PopBack(Node* head) {
    if (!head) return nullptr;
    if (head->next == head) { delete head; return nullptr; }
    Node* prev = head; while (prev->next->next != head) prev = prev->next;
    Node* last = prev->next; prev->next = head; delete last; return head;
}

static Node* RemoveMiddle(Node* head) {
    int n = Count(head); if (n == 0) return head; if (n <= 2) return PopFront(head);
    int idx = n / 2; if (idx == 0) return PopFront(head);
    Node* prev = head; for (int i = 1; i < idx; ++i) prev = prev->next;
    Node* target = prev->next; prev->next = target->next; if (target == head) head = target->next; delete target; return head;
}

static Node* DeleteValue(Node* head, int v) {
    if (!head) return nullptr;
    Node* prev = head; while (prev->next != head) prev = prev->next; // tail
    Node* cur = head;
    do {
        if (cur->data == v) {
            if (cur == head) head = (cur->next == cur) ? nullptr : cur->next;
            prev->next = cur->next; delete cur; return head;
        }
        prev = cur; cur = cur->next;
    } while (cur != head);
    return head;
}

static Node* RemoveIfEven(Node* head) {
    if (!head) return nullptr;
    bool removedAny = true;
    while (removedAny && head) {
        removedAny = false;
        // handle head even repeatedly
        while (head && head->data % 2 == 0) { head = DeleteValue(head, head->data); removedAny = true; }
        if (!head) break;
        Node* prev = head; Node* cur = head->next;
        while (cur != head) {
            if (cur->data % 2 == 0) { prev->next = cur->next; delete cur; removedAny = true; cur = prev->next; }
            else { prev = cur; cur = cur->next; }
        }
    }
    return head;
}

static Node* ReadFromFile(const char* path) {
    std::ifstream in(path);
    if (!in) { std::cerr << "Cannot open file: " << path << "\n"; return nullptr; }
    Node* head = nullptr;
    bool neg = false; long val = 0; bool inNum = false;
    while (true) {
        int ch = in.get();
        if (ch == EOF) { if (inNum) { head = AddLast(head, (int)(neg ? -val : val)); } break; }
        if (ch == '-') { if (inNum) { head = AddLast(head, (int)(neg ? -val : val)); inNum = false; val = 0; neg = false; } neg = true; }
        else if (std::isdigit(ch)) { inNum = true; val = val * 10 + (ch - '0'); }
        else { if (inNum) { head = AddLast(head, (int)(neg ? -val : val)); inNum = false; val = 0; neg = false; } }
    }
    return head;
}

} // namespace circular_impl

void run_circular(const char* file) {
    using namespace circular_impl;
    std::cout << "\n=== Кольцевой однонаправленный список ===\n";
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

    // free list
    while (head) {
        if (head->next == head) { delete head; break; }
        head = PopFront(head);
    }
}
