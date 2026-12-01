#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != nullptr) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

void displayBackward(Node* head) {
    if (head == nullptr) {
        cout << "NULL" << endl;
        return;
    }
    while (head->next != nullptr) head = head->next;
    while (head != nullptr) {
        cout << head->data << " <-> ";
        head = head->prev;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = nullptr;
    insertEnd(head, 10);
    insertEnd(head, 20);
    insertEnd(head, 30);
    displayBackward(head);
    return 0;
}
