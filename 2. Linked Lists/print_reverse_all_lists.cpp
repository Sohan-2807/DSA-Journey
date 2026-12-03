#include <iostream>
using namespace std;

// 1. Singly Linked List
struct SNode {
    int data;
    SNode* next;
    SNode(int val) : data(val), next(nullptr) {}
};

void printReverseSingly(SNode* head) {
    if (head == nullptr) return;
    printReverseSingly(head->next);
    cout << head->data << " -> ";
}

// 2. Doubly Linked List
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

void printReverseDoubly(DNode* head) {
    if (head == nullptr) {
        cout << "NULL" << endl;
        return;
    }
    DNode* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    while (tail != nullptr) {
        cout << tail->data << " <-> ";
        tail = tail->prev;
    }
    cout << "NULL" << endl;
}

// 3. Header Linked List (Grounded: header->next points to first node)
struct HNode {
    int data;
    HNode* next;
    HNode(int val) : data(val), next(nullptr) {}
};

void printReverseHeaderHelper(HNode* curr) {
    if (curr == nullptr) return;
    printReverseHeaderHelper(curr->next);
    cout << curr->data << " -> ";
}

void printReverseHeader(HNode* header) {
    if (header == nullptr || header->next == nullptr) {
        cout << "Header -> NULL" << endl;
        return;
    }
    printReverseHeaderHelper(header->next);
    cout << "Header(count=" << header->data << ")" << endl;
}

int main() {
    // 1. Singly Linked List: 10 -> 20 -> 30 -> 40 -> NULL
    SNode* sHead = new SNode(10);
    sHead->next = new SNode(20);
    sHead->next->next = new SNode(30);
    sHead->next->next->next = new SNode(40);

    cout << "Singly Linked List (Reverse): ";
    printReverseSingly(sHead);
    cout << "NULL" << endl;

    // 2. Doubly Linked List: 100 <-> 200 <-> 300 <-> NULL
    DNode* dHead = new DNode(100);
    dHead->next = new DNode(200);
    dHead->next->prev = dHead;
    dHead->next->next = new DNode(300);
    dHead->next->next->prev = dHead->next;

    cout << "Doubly Linked List (Reverse): ";
    printReverseDoubly(dHead);

    // 3. Header Linked List: Header(3) -> 1 -> 2 -> 3 -> NULL
    HNode* header = new HNode(3);
    header->next = new HNode(1);
    header->next->next = new HNode(2);
    header->next->next->next = new HNode(3);

    cout << "Header Linked List (Reverse): ";
    printReverseHeader(header);

    return 0;
}
