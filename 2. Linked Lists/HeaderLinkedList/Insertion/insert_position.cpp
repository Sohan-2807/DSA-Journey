#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

void insertAtPosition(Node* header, int val, int pos) {
    Node* temp = header;
    for (int i = 1; i < pos && temp->next != nullptr; i++) {
        temp = temp->next;
    }
    Node* newNode = new Node(val);
    newNode->next = temp->next;
    temp->next = newNode;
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
    insertAtPosition(header, 10, 1);
    insertAtPosition(header, 30, 2);
    insertAtPosition(header, 20, 2);
    display(header);
    return 0;
}
