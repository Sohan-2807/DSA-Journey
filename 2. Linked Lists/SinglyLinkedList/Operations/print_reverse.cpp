#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

void printReverse(Node* head) {
    if (head == nullptr) return;
    printReverse(head->next);
    cout << head->data << " -> ";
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

    cout << "Original: ";
    printList(head);

    cout << "Reverse:  ";
    printReverse(head);
    cout << "NULL" << endl;

    return 0;
}
