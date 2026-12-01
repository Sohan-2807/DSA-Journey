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

void deleteEnd(Node* header) {
    if (header->next == nullptr) return;
    Node* temp = header;
    while (temp->next->next != nullptr) temp = temp->next;
    delete temp->next;
    temp->next = nullptr;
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
    deleteEnd(header);
    display(header);
    return 0;
}
