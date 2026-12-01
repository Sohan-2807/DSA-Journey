#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

void insertEnd(Node* header, int val) {
    Node* temp = header;
    while (temp->next != nullptr) temp = temp->next;
    temp->next = new Node(val);
}

void deleteAtPosition(Node* header, int pos) {
    if (pos < 1 || header->next == nullptr) return;
    Node* temp = header;
    for (int i = 1; i < pos && temp->next != nullptr; i++) {
        temp = temp->next;
    }
    if (temp->next == nullptr) return;
    Node* toDelete = temp->next;
    temp->next = toDelete->next;
    delete toDelete;
}

void display(Node* header) {
    Node* temp = header->next;
    while (temp != nullptr) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* header = new Node(-1);
    insertEnd(header, 10);
    insertEnd(header, 20);
    insertEnd(header, 30);
    deleteAtPosition(header, 2);
    display(header);
    return 0;
}
