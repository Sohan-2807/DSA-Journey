#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

void printReverse(Node* head) {
    if (head == nullptr) {
        cout << "NULL" << endl;
        return;
    }

    Node* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
    }

    while (tail != nullptr) {
        cout << tail->data << " <-> ";
        tail = tail->prev;
    }
    cout << "NULL" << endl;
}

void printList(Node* head) {
    while (head != nullptr) {
        cout << head->data << " <-> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = new Node(100);
    head->next = new Node(200);
    head->next->prev = head;
    head->next->next = new Node(300);
    head->next->next->prev = head->next;

    cout << "Original: ";
    printList(head);

    cout << "Reverse:  ";
    printReverse(head);

    return 0;
}
