#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

void printReverseHelper(Node* curr) {
    if (curr == nullptr) return;
    printReverseHelper(curr->next);
    cout << curr->data << " -> ";
}

void printReverse(Node* header) {
    if (header == nullptr || header->next == nullptr) {
        cout << "Header(count=0) -> NULL" << endl;
        return;
    }
    printReverseHelper(header->next);
    cout << "Header(count=" << header->data << ")" << endl;
}

void printList(Node* header) {
    if (header == nullptr) return;
    cout << "Header(count=" << header->data << ") -> ";
    Node* curr = header->next;
    while (curr != nullptr) {
        cout << curr->data << " -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* header = new Node(3);
    header->next = new Node(1);
    header->next->next = new Node(2);
    header->next->next->next = new Node(3);

    cout << "Original: ";
    printList(header);

    cout << "Reverse:  ";
    printReverse(header);

    return 0;
}
