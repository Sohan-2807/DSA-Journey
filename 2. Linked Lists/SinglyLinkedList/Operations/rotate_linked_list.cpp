#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

// Rotate the linked list to the right by k places
Node* rotateRight(Node* head, int k) {
    if (head == nullptr || head->next == nullptr || k == 0) {
        return head;
    }

    int len = 1;
    Node* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
        len++;
    }

    k = k % len;
    if (k == 0) {
        return head;
    }

    tail->next = head;
    Node* newtail = head;
    for (int i = 1; i < len - k; i++) {
        newtail = newtail->next;
    }

    Node* newhead = newtail->next;
    newtail->next = nullptr;
    return newhead;
}

void printList(Node* head) {
    while (head != nullptr) {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);
    head->next->next->next->next = new Node(50);

    int k = 2;

    cout << "Original: ";
    printList(head);

    head = rotateRight(head, k);

    cout << "Rotated by " << k << ": ";
    printList(head);

    return 0;
}
