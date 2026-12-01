#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

void insertBeginning(Node*& head, int val) {
    Node* newNode = new Node(val);
    if (head != nullptr) {
        head->prev = newNode;
        newNode->next = head;
    }
    head = newNode;
}

void displayForward(Node* head) {
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " <-> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = nullptr;
    insertBeginning(head, 30);
    insertBeginning(head, 20);
    insertBeginning(head, 10);
    displayForward(head);
    return 0;
}
