#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val = 0) : data(val), next(nullptr) {}
};

void insertEnd(Node* header, int val) {
    Node* newNode = new Node(val);
    Node* temp = header;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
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
    insertEnd(header, 10);
    insertEnd(header, 20);
    insertEnd(header, 30);
    display(header);
    return 0;
}
